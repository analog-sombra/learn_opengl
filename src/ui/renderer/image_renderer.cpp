#include "ui/renderer/image_renderer.hpp"

#include <algorithm>
#include <cmath>
#include <cstdio>
#include <filesystem>
#include <fstream>
#include <sstream>
#include <vector>

#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#include <urlmon.h>

#include <fmt/core.h>
#include <nanosvg/nanosvg.h>
#include <nanosvg/nanosvgrast.h>

#define STB_IMAGE_IMPLEMENTATION
#include <stb_image.h>

#pragma comment(lib, "urlmon.lib")

namespace
{
constexpr unsigned int kQuadIndices[] = {
    0, 1, 2,
    2, 3, 0,
};

float Clamp01(float value)
{
    return std::clamp(value, 0.0f, 1.0f);
}
}

ImageRenderer &ImageRenderer::Instance()
{
    static ImageRenderer instance;
    return instance;
}

ImageRenderer::ImageRenderer()
    : m_Shader("shader/image.vert", "shader/image.frag"),
      m_VAO(0),
      m_VBO(0),
      m_EBO(0)
{
    glGenVertexArrays(1, &m_VAO);
    glGenBuffers(1, &m_VBO);
    glGenBuffers(1, &m_EBO);

    glBindVertexArray(m_VAO);
    glBindBuffer(GL_ARRAY_BUFFER, m_VBO);
    glBufferData(GL_ARRAY_BUFFER, 16 * sizeof(float), nullptr, GL_DYNAMIC_DRAW);

    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, m_EBO);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(kQuadIndices), kQuadIndices, GL_STATIC_DRAW);

    glEnableVertexAttribArray(0);
    glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 4 * sizeof(float), reinterpret_cast<void *>(0));
    glEnableVertexAttribArray(1);
    glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 4 * sizeof(float), reinterpret_cast<void *>(2 * sizeof(float)));

    glBindBuffer(GL_ARRAY_BUFFER, 0);
    glBindVertexArray(0);
}

ImageRenderer::~ImageRenderer()
{
    for (const auto &[_, asset] : m_TextureCache)
    {
        if (asset.texture != 0)
            glDeleteTextures(1, &asset.texture);
    }

    if (m_EBO != 0)
        glDeleteBuffers(1, &m_EBO);
    if (m_VBO != 0)
        glDeleteBuffers(1, &m_VBO);
    if (m_VAO != 0)
        glDeleteVertexArrays(1, &m_VAO);
}

bool ImageRenderer::Render(const std::string &source,
                           bool isSvg,
                           const MediaDrawParams &params,
                           int screenWidth,
                           int screenHeight)
{
    const TextureAsset *asset = nullptr;
    if (!TryGetTexture(source, isSvg, asset) || asset == nullptr)
        return false;

    if (params.width <= 0.0f || params.height <= 0.0f || asset->width <= 0 || asset->height <= 0)
        return false;

    const float imageWidth = static_cast<float>(asset->width);
    const float imageHeight = static_cast<float>(asset->height);

    const float scaleX = params.width / imageWidth;
    const float scaleY = params.height / imageHeight;
    const float scale = params.fit == ObjectFit::Cover
        ? std::max(scaleX, scaleY)
        : std::min(scaleX, scaleY);

    const float drawWidth = imageWidth * scale;
    const float drawHeight = imageHeight * scale;

    const float posX = params.x + (params.width - drawWidth) * Clamp01(params.position.x);
    const float posY = params.y + (params.height - drawHeight) * Clamp01(params.position.y);

    if (params.fit == ObjectFit::Cover)
    {
        const int scissorX = static_cast<int>(std::floor(params.x));
        const int scissorY = static_cast<int>(std::floor(static_cast<float>(screenHeight) - (params.y + params.height)));
        const int scissorW = static_cast<int>(std::ceil(params.width));
        const int scissorH = static_cast<int>(std::ceil(params.height));

        glEnable(GL_SCISSOR_TEST);
        glScissor(scissorX, scissorY, scissorW, scissorH);
    }

    UpdateGeometry(posX, posY, drawWidth, drawHeight);

    m_Shader.Bind();
    m_Shader.SetUniform2f("u_ScreenSize", static_cast<float>(screenWidth), static_cast<float>(screenHeight));
    m_Shader.SetUniform1i("u_Texture", 0);

    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, asset->texture);
    glBindVertexArray(m_VAO);
    glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, nullptr);
    glBindVertexArray(0);
    glBindTexture(GL_TEXTURE_2D, 0);

    if (params.fit == ObjectFit::Cover)
        glDisable(GL_SCISSOR_TEST);

    return true;
}

bool ImageRenderer::QueryImageSize(const std::string &source, bool isSvg, int &width, int &height)
{
    const TextureAsset *asset = nullptr;
    if (!TryGetTexture(source, isSvg, asset) || asset == nullptr)
        return false;

    width = asset->width;
    height = asset->height;
    return true;
}

bool ImageRenderer::TryGetTexture(const std::string &source, bool isSvg, const TextureAsset *&asset)
{
    if (source.empty())
    {
        asset = nullptr;
        return false;
    }

    const std::string key = CacheKey(source, isSvg);
    auto found = m_TextureCache.find(key);
    if (found != m_TextureCache.end())
    {
        asset = &found->second;
        return true;
    }

    TextureAsset loaded;
    if (!LoadTexture(source, isSvg, loaded))
    {
        asset = nullptr;
        return false;
    }

    const auto [it, inserted] = m_TextureCache.emplace(key, loaded);
    (void)inserted;
    asset = &it->second;
    return true;
}

bool ImageRenderer::LoadTexture(const std::string &source, bool isSvg, TextureAsset &asset)
{
    std::string bytes;
    if (!LoadBytes(source, bytes))
        return false;

    return isSvg
        ? DecodeSvgTexture(bytes, asset)
        : DecodeRasterTexture(bytes, asset);
}

bool ImageRenderer::LoadBytes(const std::string &source, std::string &bytes) const
{
    bytes.clear();

    if (IsRemoteUrl(source))
    {
        char cacheFile[MAX_PATH] = {};
        const HRESULT hr = URLDownloadToCacheFileA(nullptr, source.c_str(), cacheFile, MAX_PATH, 0, nullptr);
        if (FAILED(hr))
        {
            fmt::print("Failed to download URL: {}\n", source);
            return false;
        }

        std::ifstream stream(cacheFile, std::ios::binary);
        if (!stream)
        {
            std::remove(cacheFile);
            return false;
        }

        std::ostringstream oss;
        oss << stream.rdbuf();
        bytes = oss.str();
        stream.close();
        std::remove(cacheFile);
        return !bytes.empty();
    }

    std::ifstream stream(source, std::ios::binary);
    if (!stream)
    {
        fmt::print("Failed to open file: {}\n", source);
        return false;
    }

    std::ostringstream oss;
    oss << stream.rdbuf();
    bytes = oss.str();
    return !bytes.empty();
}

bool ImageRenderer::IsRemoteUrl(const std::string &source) const
{
    return source.rfind("http://", 0) == 0 || source.rfind("https://", 0) == 0;
}

bool ImageRenderer::DecodeRasterTexture(const std::string &bytes, TextureAsset &asset) const
{
    int width = 0;
    int height = 0;
    int channels = 0;
    unsigned char *decoded = stbi_load_from_memory(
        reinterpret_cast<const stbi_uc *>(bytes.data()),
        static_cast<int>(bytes.size()),
        &width,
        &height,
        &channels,
        STBI_rgb_alpha);

    if (decoded == nullptr)
    {
        fmt::print("stb_image decode failed\n");
        return false;
    }

    const bool ok = UploadTexture(decoded, width, height, asset);
    stbi_image_free(decoded);
    return ok;
}

bool ImageRenderer::DecodeSvgTexture(const std::string &bytes, TextureAsset &asset) const
{
    std::vector<char> svgData(bytes.begin(), bytes.end());
    svgData.push_back('\0');

    NSVGimage *image = nsvgParse(svgData.data(), "px", 96.0f);
    if (image == nullptr)
    {
        fmt::print("Failed to parse SVG content\n");
        return false;
    }

    const int width = std::max(1, static_cast<int>(std::ceil(image->width)));
    const int height = std::max(1, static_cast<int>(std::ceil(image->height)));

    NSVGrasterizer *rasterizer = nsvgCreateRasterizer();
    if (rasterizer == nullptr)
    {
        nsvgDelete(image);
        return false;
    }

    std::vector<unsigned char> pixels(static_cast<size_t>(width) * static_cast<size_t>(height) * 4, 0);
    nsvgRasterize(rasterizer, image, 0.0f, 0.0f, 1.0f, pixels.data(), width, height, width * 4);

    nsvgDeleteRasterizer(rasterizer);
    nsvgDelete(image);

    return UploadTexture(pixels.data(), width, height, asset);
}

bool ImageRenderer::UploadTexture(const unsigned char *rgbaPixels, int width, int height, TextureAsset &asset) const
{
    if (rgbaPixels == nullptr || width <= 0 || height <= 0)
        return false;

    unsigned int texture = 0;
    glGenTextures(1, &texture);
    glBindTexture(GL_TEXTURE_2D, texture);

    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

    glTexImage2D(GL_TEXTURE_2D,
                 0,
                 GL_RGBA8,
                 width,
                 height,
                 0,
                 GL_RGBA,
                 GL_UNSIGNED_BYTE,
                 rgbaPixels);

    glBindTexture(GL_TEXTURE_2D, 0);

    asset.texture = texture;
    asset.width = width;
    asset.height = height;
    return true;
}

void ImageRenderer::UpdateGeometry(float x, float y, float width, float height)
{
    const float vertices[] = {
        x, y, 0.0f, 0.0f,
        x + width, y, 1.0f, 0.0f,
        x + width, y + height, 1.0f, 1.0f,
        x, y + height, 0.0f, 1.0f,
    };

    glBindBuffer(GL_ARRAY_BUFFER, m_VBO);
    glBufferSubData(GL_ARRAY_BUFFER, 0, sizeof(vertices), vertices);
    glBindBuffer(GL_ARRAY_BUFFER, 0);
}

std::string ImageRenderer::CacheKey(const std::string &source, bool isSvg) const
{
    return (isSvg ? "svg:" : "img:") + source;
}
