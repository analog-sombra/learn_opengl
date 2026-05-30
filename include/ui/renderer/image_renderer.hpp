#ifndef UILIB_UI_RENDERER_IMAGE_RENDERER_HPP
#define UILIB_UI_RENDERER_IMAGE_RENDERER_HPP

#include <string>
#include <unordered_map>

#include <glad/glad.h>

#include "shader.hpp"
#include "ui/renderer/ui_renderer.hpp"

enum class ObjectFit
{
    Contain,
    Cover,
};

struct ObjectPosition
{
    float x = 0.5f; // 0.0 left, 0.5 center, 1.0 right
    float y = 0.5f; // 0.0 top, 0.5 center, 1.0 bottom

    static ObjectPosition Center()
    {
        return ObjectPosition{0.5f, 0.5f};
    }
};

struct MediaDrawParams
{
    float x = 0.0f;
    float y = 0.0f;
    float width = 0.0f;
    float height = 0.0f;
    ObjectFit fit = ObjectFit::Contain;
    ObjectPosition position = ObjectPosition::Center();
};

class ImageRenderer : public UIRenderer
{
public:
    static ImageRenderer &Instance();

    bool Render(const std::string &source,
                bool isSvg,
                const MediaDrawParams &params,
                int screenWidth,
                int screenHeight);

    bool QueryImageSize(const std::string &source, bool isSvg, int &width, int &height);

private:
    struct TextureAsset
    {
        unsigned int texture = 0;
        int width = 0;
        int height = 0;
    };

    ImageRenderer();
    ~ImageRenderer() override;

    ImageRenderer(const ImageRenderer &) = delete;
    ImageRenderer &operator=(const ImageRenderer &) = delete;

    bool TryGetTexture(const std::string &source, bool isSvg, const TextureAsset *&asset);
    bool LoadTexture(const std::string &source, bool isSvg, TextureAsset &asset);

    bool LoadBytes(const std::string &source, std::string &bytes) const;
    bool IsRemoteUrl(const std::string &source) const;

    bool DecodeRasterTexture(const std::string &bytes, TextureAsset &asset) const;
    bool DecodeSvgTexture(const std::string &bytes, TextureAsset &asset) const;
    bool UploadTexture(const unsigned char *rgbaPixels, int width, int height, TextureAsset &asset) const;

    void UpdateGeometry(float x, float y, float width, float height);
    std::string CacheKey(const std::string &source, bool isSvg) const;

    Shader m_Shader;
    unsigned int m_VAO;
    unsigned int m_VBO;
    unsigned int m_EBO;
    std::unordered_map<std::string, TextureAsset> m_TextureCache;
};

#endif // UILIB_UI_RENDERER_IMAGE_RENDERER_HPP
