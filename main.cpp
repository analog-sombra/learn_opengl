
#include <cstdlib>
#include <memory>

#include <fmt/core.h>
#include <string>

#include "ui/navigation/pages.hpp"
#include "ui/navigation/router.hpp"
#include "ui/components/button.hpp"
#include "ui/components/image.hpp"
#include "ui/components/text.hpp"
#include "ui/layout/column.hpp"
#include "ui/layout/container.hpp"
#include "ui/layout/flex.hpp"
#include "ui/layout/position.hpp"
#include "ui/layout/row.hpp"
#include "ui/layout/scrollbox.hpp"
#include "ui/layout/stack.hpp"
#include "ui/renderer/text_renderer.hpp"
#include "ui/renderer/window_renderer.hpp"
#include "ui/state/component_registry.hpp"
#include "ui/state/store.hpp"

namespace
{
    std::unique_ptr<UIComponent> BuildHomePage(ui::navigation::AppContext &ctx)
    {
        auto root = std::make_unique<Container>(ContainerProps{
            .childHorizontalAlignment = AxisAlignment::Center,
            .childVerticalAlignment = AxisAlignment::Start,
            .padding = EdgeInsets::All(42.0f),
        });

        auto page = std::make_unique<Column>(ColumnProps{
            .width = 860.0f,
            .spacing = 18.0f,
            .crossAlignment = CrossAxisAlignment::Center,
        });

        auto hero = std::make_unique<Container>(ContainerProps{
            .width = 760.0f,
            // .height = 380.0f,
            // .minWidth = 620.0f,
            // .maxWidth = 920.0f,
            // .minHeight = 320.0f,
            // .maxHeight = 520.0f,
            .radius = 12.0f,
            .backgroundColor = Color::FromBytes(30, 38, 52, 245),
            .childHorizontalAlignment = AxisAlignment::Stretch,
            .childVerticalAlignment = AxisAlignment::Stretch,
            .padding = EdgeInsets::All(28.0f),
        });

        auto heroStack = std::make_unique<Stack>(StackProps{
            .padding = EdgeInsets::All(0.0f),
        });

        auto heroColumn = std::make_unique<Column>(ColumnProps{
            .spacing = 14.0f,
            .mainAlignment = MainAxisAlignment::Start,
            .crossAlignment = CrossAxisAlignment::Start,
        });

        auto title = std::make_unique<Title>(TextProps{
            .text = "UI library prototype",
            .fontSize = 38.0f,
            .color = Color::FromBytes(237, 242, 250),
        });
        title->SetKey("home.title");
        heroColumn->AddChild(std::move(title));

        heroColumn->AddChild(std::make_unique<Subtitle>(TextProps{
            .text = "No more manual x/y for every component. Layout controls placement.",
            .fontSize = 22.0f,
            .color = Color::FromBytes(179, 191, 209),
            .margin = EdgeInsets::Only(0.0f, 0.0f, 0.0f, 8.0f),
        }));

        auto actions = std::make_unique<Row>(RowProps{
            .spacing = 12.0f,
            .mainAlignment = MainAxisAlignment::Start,
            .crossAlignment = CrossAxisAlignment::Center,
            .margin = EdgeInsets::Only(0.0f, 8.0f, 0.0f, 0.0f),
        });

        auto primaryButton = std::make_unique<Button>(ButtonProps{
            .width = 240.0f,
            .height = 72.0f,
            .child = Text({
                .text = ctx.state->GetOr<std::string>("home.cta.label", "Open Details"),
                .fontSize = 24.0f,
                .color = Color::White(),
            }),
            .style = []
            {
            ButtonStyle style;
            style.normalColor = Color::FromBytes(38, 111, 220);
            style.hoverColor = Color::FromBytes(52, 132, 240);
            style.pressColor = Color::FromBytes(25, 84, 174);
            style.radius = 40.0f;
            return style; }(),
        });
        primaryButton->SetKey("home.primaryButton");

        primaryButton->onClick = [state = ctx.state, router = ctx.router]()
        {
            const int nextClicks = state->GetOr<int>("home.cta.clicks", 0) + 1;
            const std::string nextLabel = nextClicks % 2 == 0 ? "Open Details" : "Go Again";

            auto tx = state->BeginTransaction();
            tx.Set<int>("home.cta.clicks", nextClicks);
            tx.Set<std::string>("home.cta.label", nextLabel);
            tx.Commit();

            if (!router->Navigate("details", {{"click", std::to_string(nextClicks)}}))
                fmt::print("Navigation blocked: {}\n", router->LastError());
            else
                fmt::print("Navigated to '{}' | clicks={}\n", router->Current().name, nextClicks);
        };

        auto galleryButton = std::make_unique<Button>(ButtonProps{
            .width = 210.0f,
            .height = 72.0f,
            .child = Text({
                .text = "Open Gallery",
                .fontSize = 22.0f,
                .color = Color::FromBytes(223, 231, 243),
            }),
            .style = []
            {
            ButtonStyle style;
            style.normalColor = Color::FromBytes(68, 82, 104);
            style.hoverColor = Color::FromBytes(84, 100, 124);
            style.pressColor = Color::FromBytes(56, 69, 89);
            style.radius = 18.0f;
            return style; }(),
        });
        galleryButton->SetKey("home.galleryButton");
        galleryButton->onClick = [router = ctx.router]()
        {
            router->Navigate("gallery");
        };

        actions->AddChild(std::move(primaryButton));
        actions->AddChild(std::move(galleryButton));
        heroColumn->AddChild(std::move(actions));

        heroColumn->AddChild(std::make_unique<Text>(TextProps{
            .text = "Unsplash image demo (URL source + object-fit)",
            .fontSize = 16.0f,
            .color = Color::FromBytes(165, 181, 204),
            .margin = EdgeInsets::Only(0.0f, 4.0f, 0.0f, 0.0f),
        }));

        auto mediaRow = std::make_unique<Row>(RowProps{
            .spacing = 12.0f,
            .mainAlignment = MainAxisAlignment::Start,
            .crossAlignment = CrossAxisAlignment::Start,
            .padding = EdgeInsets::Only(0.0f, 6.0f, 0.0f, 0.0f),
        });

        mediaRow->AddChild(std::make_unique<Image>(ImageProps{
            .width = 346.0f,
            .source = "https://images.unsplash.com/photo-1500530855697-b586d89ba3ee?auto=format&fit=crop&w=1400&q=80",
            .objectFit = ObjectFit::Cover,
            .objectPosition = ObjectPosition{0.5f, 0.5f},
        }));

        mediaRow->AddChild(std::make_unique<Image>(ImageProps{
            .height = 132.0f,
            .source = "https://images.unsplash.com/photo-1491553895911-0055eca6402d?auto=format&fit=crop&w=1400&q=80",
            .objectFit = ObjectFit::Contain,
            .objectPosition = ObjectPosition{0.5f, 0.5f},
        }));

        heroColumn->AddChild(std::move(mediaRow));

        auto badge = std::make_unique<Position>(PositionProps{
            .width = 704.0f,
            .height = 324.0f,
            .minWidth = 320.0f,
            .minHeight = 120.0f,
            .offsetX = -12.0f,
            .offsetY = 10.0f,
            .anchor = PositionAnchor::TopRight,
        });
        badge->SetChild(std::make_unique<Text>(TextProps{
            .text = "ALPHA",
            .fontSize = 14.0f,
            .color = Color::FromBytes(130, 211, 255),
        }));

        heroStack->AddChild(std::move(heroColumn));
        heroStack->AddChild(std::move(badge));
        hero->SetChild(std::move(heroStack));
        page->AddChild(std::move(hero));
        root->SetChild(std::move(page));
        return root;
    }

    std::unique_ptr<UIComponent> BuildDetailsPage(ui::navigation::AppContext &ctx)
    {
        const auto &route = ctx.router->Current();
        const std::string clickCount = route.params.count("click") ? route.params.at("click") : "0";

        auto root = std::make_unique<Container>(ContainerProps{
            .childHorizontalAlignment = AxisAlignment::Center,
            .childVerticalAlignment = AxisAlignment::Start,
            .padding = EdgeInsets::All(42.0f),
        });

        auto card = std::make_unique<Container>(ContainerProps{
            .width = 760.0f,
            .radius = 12.0f,
            .backgroundColor = Color::FromBytes(36, 42, 56, 245),
            .childHorizontalAlignment = AxisAlignment::Stretch,
            .childVerticalAlignment = AxisAlignment::Stretch,
            .padding = EdgeInsets::All(28.0f),
        });

        auto column = std::make_unique<Column>(ColumnProps{.spacing = 12.0f});
        auto title = std::make_unique<Title>(TextProps{
            .text = "Details Page",
            .fontSize = 34.0f,
            .color = Color::FromBytes(240, 244, 251),
        });
        title->SetKey("details.title");
        column->AddChild(std::move(title));

        column->AddChild(std::make_unique<Text>(TextProps{
            .text = "Arrived via navigation. Click count: " + clickCount,
            .fontSize = 20.0f,
            .color = Color::FromBytes(180, 196, 220),
        }));

        auto backButton = std::make_unique<Button>(ButtonProps{
            .width = 190.0f,
            .height = 60.0f,
            .child = Text({.text = "Back Home", .fontSize = 20.0f}),
        });
        backButton->SetKey("details.backButton");
        backButton->onClick = [router = ctx.router]()
        {
            router->Reset("home");
        };
        column->AddChild(std::move(backButton));

        card->SetChild(std::move(column));
        root->SetChild(std::move(card));
        return root;
    }

    std::unique_ptr<UIComponent> BuildGalleryPage(ui::navigation::AppContext &ctx)
    {
        auto root = std::make_unique<Container>(ContainerProps{
            .childHorizontalAlignment = AxisAlignment::Center,
            .childVerticalAlignment = AxisAlignment::Start,
            .padding = EdgeInsets::All(42.0f),
        });

        auto card = std::make_unique<Container>(ContainerProps{
            .width = 860.0f,
            .radius = 12.0f,
            .backgroundColor = Color::FromBytes(36, 42, 56, 245),
            .childHorizontalAlignment = AxisAlignment::Stretch,
            .childVerticalAlignment = AxisAlignment::Stretch,
            .padding = EdgeInsets::All(24.0f),
        });

        auto column = std::make_unique<Column>(ColumnProps{.spacing = 12.0f});
        column->AddChild(std::make_unique<Title>(TextProps{.text = "Gallery Page", .fontSize = 30.0f, .color = Color::FromBytes(240, 244, 251)}));

        auto row = std::make_unique<Row>(RowProps{.spacing = 12.0f});
        row->AddChild(std::make_unique<Image>(ImageProps{
            .width = 380.0f,
            .source = "https://images.unsplash.com/photo-1470770903676-69b98201ea1c?auto=format&fit=crop&w=1400&q=80",
            .objectFit = ObjectFit::Cover,
        }));
        row->AddChild(std::make_unique<Image>(ImageProps{
            .height = 160.0f,
            .source = "https://images.unsplash.com/photo-1469474968028-56623f02e42e?auto=format&fit=crop&w=1400&q=80",
            .objectFit = ObjectFit::Contain,
        }));
        column->AddChild(std::move(row));

        auto backButton = std::make_unique<Button>(ButtonProps{
            .width = 190.0f,
            .height = 58.0f,
            .child = Text({.text = "Back Home", .fontSize = 20.0f}),
        });
        backButton->onClick = [router = ctx.router]()
        {
            router->Reset("home");
        };
        column->AddChild(std::move(backButton));

        card->SetChild(std::move(column));
        root->SetChild(std::move(card));
        return root;
    }

    ui::navigation::PageRegistry BuildPages()
    {
        ui::navigation::PageRegistry pages;
        pages.Register("home", BuildHomePage);
        pages.Register("details", BuildDetailsPage);
        pages.Register("gallery", BuildGalleryPage);
        return pages;
    }
}

int main()
{
    auto appState = std::make_shared<ui::state::Store>();
    auto router = std::make_shared<ui::navigation::Router>(ui::navigation::Route{"home", {}});
    router->AddGuard([](const ui::navigation::Route &from, const ui::navigation::Route &to, std::string &reason)
    {
        (void)from;
        if (to.name.empty())
        {
            reason = "route name cannot be empty";
            return false;
        }
        return true;
    });

    appState->Set<std::string>("home.cta.label", "Open Details");
    appState->Set<int>("home.cta.clicks", 0);

    RendererConfig config;
    config.windowTitle = "uilib";
    config.windowWidth = 1024;
    config.windowHeight = 768;
    config.openglMajorVersion = 4;
    config.openglMinorVersion = 3;
    config.debugContext = true;
    config.vsync = false;
    config.clearColor = Color::FromBytes(20, 23, 31);
    config.showFpsInTitle = true;
    config.fpsUpdateIntervalSeconds = 0.5f;

    Renderer renderer(config);
    if (!renderer.IsReady())
        return EXIT_FAILURE;

    TextRenderer textRenderer(48);
    if (!textRenderer.IsReady())
        return EXIT_FAILURE;

    ui::navigation::AppContext appCtx{
        .state = appState,
        .router = router,
        .registry = &ui::state::ComponentRegistry::Instance(),
    };

    ui::navigation::PageRegistry pages = BuildPages();

    appCtx.registry->Clear();
    std::unique_ptr<UIComponent> rootUI = pages.BuildCurrent(appCtx);

    auto stateAnySub = appState->SubscribeAny([](const std::string &key, const std::any &newValue, const std::any &oldValue)
    {
        (void)newValue;
        (void)oldValue;
        fmt::print("[state] changed: {}\n", key);
    });

    auto labelSync = appState->Subscribe<std::string>("home.cta.label", [](const std::string &newValue, const std::string &oldValue)
    {
        (void)oldValue;
        if (auto *button = ui::state::ComponentRegistry::Instance().As<Button>("home.primaryButton"))
            button->child.value = newValue;

        if (auto *title = ui::state::ComponentRegistry::Instance().As<Title>("home.title"))
            title->value = "UI library prototype (" + newValue + ")";
    }, true);

    bool routeChanged = false;
    auto routeSub = router->Subscribe([&](const ui::navigation::Route &from, const ui::navigation::Route &to)
    {
        (void)from;
        fmt::print("[route] {}\n", to.name);
        routeChanged = true;
    });

    while (!renderer.ShouldClose())
    {
        if (routeChanged)
        {
            appCtx.registry->Clear();
            rootUI = pages.BuildCurrent(appCtx);
            routeChanged = false;
        }

        renderer.HandleDefaultInput();
        rootUI->Update(renderer.Window());
        renderer.BeginFrame();
        rootUI->SetLayoutRect(UIRect{
            0.0f,
            0.0f,
            static_cast<float>(renderer.FramebufferWidth()),
            static_cast<float>(renderer.FramebufferHeight()),
        });
        rootUI->Render(textRenderer, renderer.FramebufferWidth(), renderer.FramebufferHeight());
        renderer.EndFrame();
    }

    return EXIT_SUCCESS;
}

// int main(int argc, char *argv[])
// {

//     (void)argc;
//     (void)argv;

//     if (!glfwInit())
//     {
//         fmt::print("Failed to initialize GLFW\n");
//         return EXIT_FAILURE;
//     }

//     glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 4);
//     glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
//     glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
//     glfwWindowHint(GLFW_OPENGL_DEBUG_CONTEXT, GLFW_TRUE);

//     GLFWwindow *window = glfwCreateWindow(1024, 768, "uilib", nullptr, nullptr);

//     if (!window)
//     {
//         glfwTerminate();
//         fmt::print("Failed to create GLFW window\n");
//         return EXIT_FAILURE;
//     }

//     glfwMakeContextCurrent(window);
//     glfwSwapInterval(1); // Enable vsync

//     if (!gladLoadGLLoader(reinterpret_cast<GLADloadproc>(glfwGetProcAddress)))
//     {
//         fmt::print("Failed to initialize GLAD\n");
//         return EXIT_FAILURE;
//     }

//     SetupOpenGLDebugCallback();

//     getOpenGLVersionInfo();

//     int fb_w{}, fb_h{};
//     glfwGetFramebufferSize(window, &fb_w, &fb_h);
//     glViewport(0, 0, fb_w, fb_h);
//     glfwSetFramebufferSizeCallback(window, framebuffer_size_callback);

//     float points[] = {
//         -0.5f,
//         -0.5f,
//         0.5f,
//         -0.5f,
//         0.5f,
//         0.5f,

//         // 0.5f, 0.5f,
//         -0.5f,
//         0.5f,
//         // -0.5f, -0.5f
//     };

//     unsigned int indices[] = {
//         0, 1, 2,
//         2, 3, 0};

//     unsigned int vao;
//     glGenVertexArrays(1, &vao);
//     glBindVertexArray(vao);

//     unsigned int buffer;
//     glGenBuffers(1, &buffer);
//     glBindBuffer(GL_ARRAY_BUFFER, buffer);
//     glBufferData(GL_ARRAY_BUFFER, sizeof(points), points, GL_STATIC_DRAW);

//     glEnableVertexAttribArray(0);
//     glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 2 * sizeof(float), 0);

//     unsigned int ibo;
//     glGenBuffers(1, &ibo);
//     glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, ibo);
//     glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(indices), indices, GL_STATIC_DRAW);

//     std::string vertexShader = ReadTextFile("shader/triangle.vert");
//     std::string fragmentShader = ReadTextFile("shader/triangle.frag");
//     if (vertexShader.empty() || fragmentShader.empty())
//     {
//         glfwTerminate();
//         return EXIT_FAILURE;
//     }

//     unsigned int shader = CreateShader(vertexShader, fragmentShader);
//     glUseProgram(shader);

//     int location = glGetUniformLocation(shader, "u_Color");
//     glUniform4f(location, 0.8f, 0.3f, 0.2f, 1.0f);

//     // -------------------------------------------------------------------------
//     // Main loop
//     // -------------------------------------------------------------------------

//     float r = 0.0f;
//     float increment = 0.01f;
//     while (!glfwWindowShouldClose(window))
//     {
//         processInput(window);

//         glClearColor(0.12f, 0.12f, 0.14f, 1.0f);
//         glClear(GL_COLOR_BUFFER_BIT);

//         glUniform4f(location, r, 0.3f, 0.2f, 1.0f);

//         // glDrawArrays(GL_TRIANGLES, 0, 4);
//         glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, nullptr);

//         if (r > 1.0f)
//             increment = -0.01f;
//         else if (r < 0.0f)
//             increment = 0.01f;
//         r += increment;

//         glfwSwapBuffers(window);
//         glfwPollEvents();
//     }
//     glDeleteProgram(shader);

//     glfwTerminate();
//     return EXIT_SUCCESS;
// }