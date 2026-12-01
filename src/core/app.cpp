
#include "app.h"

#include "log.h"
#include "imgui.h"
#include "imguiThemes.h"
#include "backends/imgui_impl_sdl3.h"
#include "backends/imgui_impl_sdlrenderer3.h"
#include <stdio.h>
#include <SDL3/SDL.h>
#include <string>
#include <stdint.h>
#include "debugUtils.h"

#include "level.h"
#include "input.h"
#include <time.h>

void drawImguiDockingPreview();
void setImGuiWindowsTransparent();
void testResolutions(SDL_Window* window);

static bool s_isWindowFullscreen = false;

void setVSync(SDL_Window* window, bool enabled)
{
    s_vsyncEnabled = enabled;
    SDL_SetRenderVSync(s_renderer, s_vsyncEnabled);

    SDL_GPUPresentMode presentMode = SDL_GPU_PRESENTMODE_IMMEDIATE;

    // IMMEDIATE (unlocked with tearing) MAILBOX (unlocked without tearing)
    SDL_GPUDevice* gpuDevice = SDL_GetGPURendererDevice(s_renderer);

    if (s_vsyncEnabled)
    {
        presentMode = SDL_GPU_PRESENTMODE_VSYNC;
    }
    else
    {
        if (SDL_WindowSupportsGPUPresentMode(gpuDevice, window, SDL_GPU_PRESENTMODE_IMMEDIATE))
        {
            presentMode = SDL_GPU_PRESENTMODE_IMMEDIATE;
        }
        else if (SDL_WindowSupportsGPUPresentMode(gpuDevice, window, SDL_GPU_PRESENTMODE_MAILBOX))
        {
            presentMode = SDL_GPU_PRESENTMODE_MAILBOX;
        }
    }

    SDL_SetGPUSwapchainParameters(gpuDevice, window, SDL_GPU_SWAPCHAINCOMPOSITION_SDR, presentMode);
    D_LOG(LOG, "VSync is %s", s_vsyncEnabled ? "enabled" : "disabled");
}

void toggleVSync(SDL_Window* window)
{
    setVSync(window, !s_vsyncEnabled);
}

void toggleFullscreen(SDL_Window* window)
{
    s_isWindowFullscreen = !s_isWindowFullscreen;
    SDL_SetWindowFullscreen(window, s_isWindowFullscreen);
}

void debugRenderDriverInfo()
{
    D_LOG(MINI, "Available renderer drivers: ");
    for (uint8_t i = 0; i < SDL_GetNumRenderDrivers(); ++i)
    {
        D_LOG(MINI, "%i. %s", i, SDL_GetRenderDriver(i));
    }

    SDL_PropertiesID properties = SDL_GetRendererProperties(s_renderer);
    const char* renderName = SDL_GetStringProperty(properties, SDL_PROP_RENDERER_NAME_STRING, "No render driver found");
    D_LOG(MINI, "Render driver used: %s", renderName);
}

void debugSupportedShaderFormats(SDL_GPUShaderFormat supportedShaderFormats)
{
    if (supportedShaderFormats & SDL_GPU_SHADERFORMAT_PRIVATE)
    {
        D_LOG(MINI, "NDA'd Platform shaders supported");
    }
    if (supportedShaderFormats & SDL_GPU_SHADERFORMAT_SPIRV)
    {
        D_LOG(MINI, "SPIR-V shaders for Vulkan supported");
    }
    if (supportedShaderFormats & SDL_GPU_SHADERFORMAT_DXBC)
    {
        D_LOG(MINI, "DXBC SM5_1 shaders for D3D12 supported");
    }
    if (supportedShaderFormats & SDL_GPU_SHADERFORMAT_DXIL)
    {
        D_LOG(MINI, "DXIL SM6_0 shaders for D3D12 supported");
    }
    if (supportedShaderFormats & SDL_GPU_SHADERFORMAT_MSL)
    {
        D_LOG(MINI, "MSL shaders for Metal supported");
    }
    if (supportedShaderFormats & SDL_GPU_SHADERFORMAT_METALLIB)
    {
        D_LOG(MINI, "Precompiled metallib shaders for Metal supported");
    }
}

void App::run()
{
    srand(time(0));
    init();
    LevelManager::getCurrentLevel()->start();
    update();
    quit();
}

void App::init()
{
    initSDL();
    initImgui();
    toggleFullscreen(_window);
}

void App::update()
{
    bool showDemoWindow = true;

    uint64_t lastFrameTimestamp = SDL_GetTicks();
    float accumulator = 0.0f;

    while (true)
    {
        uint64_t currentFrameTimeStamp = SDL_GetTicks();
        uint64_t millisecondsSinceLastFrame = currentFrameTimeStamp - lastFrameTimestamp;
        millisecondsSinceLastFrame = min(millisecondsSinceLastFrame, (uint64_t)k_maxFrameTimeAllowed);

        accumulator += millisecondsSinceLastFrame;
        lastFrameTimestamp = currentFrameTimeStamp;

        SDL_Event event;
        while (SDL_PollEvent(&event))
        {
            ImGui_ImplSDL3_ProcessEvent(&event);

            bool didRequestWindowClose = event.type == SDL_EVENT_WINDOW_CLOSE_REQUESTED && event.window.windowID == SDL_GetWindowID(_window);
            if (event.type == SDL_EVENT_QUIT || didRequestWindowClose)
            {
                return;
            }

            if (event.type == SDL_EVENT_WINDOW_ENTER_FULLSCREEN || event.type == SDL_EVENT_WINDOW_LEAVE_FULLSCREEN)
            {
                int windowWidth = 0;
                int windowHeight = 0;
                SDL_GetWindowSize(_window, &windowWidth, &windowHeight);
                s_currentRenderScale = windowHeight / k_baseGameHeight;
            }

            _handleKeyboardInput(event);
            _handleMouseInput(event);

            //TODO: Remove press esc to close game
            if (_wasKeyPressedThisFrame(SDL_SCANCODE_ESCAPE))
            {
                copyAllChangesToClipboard();
                return;
            }
        }

        while (accumulator >= k_targetMillisecondsBetweenFrames)
        {
            LevelManager::getCurrentLevel()->update();

#ifndef RELEASE_BUILD
            testResolutions(_window);
#endif // !RELEASE_BUILD

            _resetKeyboardAndMouseInput();
            accumulator -= k_targetMillisecondsBetweenFrames;
        }

        //TODO: Fix. Hacky fix for now for jittery movement. Force renderALpha to be 0.4 since it looks smooth
        float renderAlpha = 0.5f;

        ImGui_ImplSDLRenderer3_NewFrame();
        ImGui_ImplSDL3_NewFrame();
        ImGui::NewFrame();

        drawImguiDockingPreview();
        imguiThemes::green();
        setImGuiWindowsTransparent();

        if (showDemoWindow)
        {
            ImGui::ShowDemoWindow(&showDemoWindow);
        }

        render(renderAlpha);
    }
}

void App::render(float renderAlpha)
{
    SDL_SetRenderDrawColor(s_renderer, 255, 255, 255, 255);
    SDL_RenderClear(s_renderer);

    LevelManager::getCurrentLevel()->render(renderAlpha);

    LevelManager::getCurrentLevel()->imguiRender();
    ImGui::Render();

    // TODO: improve this Disable logical size for ImGui rendering at native resolution
    int windowWidth = 0;
    int windowHeight = 0;
    SDL_GetWindowSize(_window, &windowWidth, &windowHeight);
    SDL_SetRenderLogicalPresentation(s_renderer, windowWidth, windowHeight, SDL_LOGICAL_PRESENTATION_INTEGER_SCALE);
    ImGui_ImplSDLRenderer3_RenderDrawData(ImGui::GetDrawData(), s_renderer);

    // Restore logical size for game rendering
    SDL_SetRenderLogicalPresentation(s_renderer, k_baseGameWidth, k_baseGameHeight, SDL_LOGICAL_PRESENTATION_INTEGER_SCALE);
    SDL_RenderPresent(s_renderer);
}

void App::quit()
{
    ImGui_ImplSDLRenderer3_Shutdown();
    ImGui_ImplSDL3_Shutdown();
    ImGui::DestroyContext();

    SDL_DestroyRenderer(s_renderer);
    SDL_DestroyWindow(_window);
    SDL_Quit();
}

void App::initSDL()
{
    if (!SDL_Init(SDL_INIT_VIDEO))
    {
        D_ASSERT(false, "Failed to init sdl %s", SDL_GetError());
        return;
    }

    _window = SDL_CreateWindow("plato", k_baseGameWidth, k_baseGameHeight, 0);
    if (!_window)
    {
        D_ASSERT(false, "SDL_CreateWindow(): %s", SDL_GetError());
        return;
    }

    s_renderer = SDL_CreateRenderer(_window, SDL_GPU_RENDERER);
    if (!s_renderer)
    {
        D_ASSERT(false, "SDL_CreateRenderer(): %s", SDL_GetError());
        return;
    }

    SDL_GPUDevice* gpuDevice = SDL_GetGPURendererDevice(s_renderer);
    if (!gpuDevice)
    {
        D_ASSERT(false, "SDL_GetGPURendererDevice() couldn't get a GPU Device");
        return;
    }

    debugRenderDriverInfo();
    D_LOG(LOG, "GPU Driver used: %s", SDL_GetGPUDeviceDriver(gpuDevice));

    SDL_GPUShaderFormat supportedShaderFormats = SDL_GetGPUShaderFormats(gpuDevice);
    debugSupportedShaderFormats(supportedShaderFormats);

    if (supportedShaderFormats == SDL_GPU_SHADERFORMAT_INVALID) 
    {
        D_ASSERT(false, "SDL_GetGPUShaderFormats() device doesn't support any of the shader formats");
        return;
    }

    setVSync(_window, true);

    SDL_SetRenderLogicalPresentation(s_renderer, k_baseGameWidth, k_baseGameHeight, SDL_LOGICAL_PRESENTATION_INTEGER_SCALE);
    // Change window size after we set the render size to the original 320x180
    // Only the mouse input needs to be adjusted taking into account the current window size.
    // Everything else adapts to the window size as if the size was still 320x180
    SDL_SetWindowSize(_window, k_displayWindowWidth, k_displayWindowHeight);
    SDL_SetWindowPosition(_window, SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED);
}

void App::initImgui()
{
    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    ImGui_ImplSDL3_InitForSDLRenderer(_window, s_renderer);
    ImGui_ImplSDLRenderer3_Init(s_renderer);

    ImGuiIO& io = ImGui::GetIO();
    io.ConfigFlags |= ImGuiConfigFlags_DockingEnable;
    io.DisplaySize = ImVec2(static_cast<float>(k_displayWindowWidth), static_cast<float>(k_displayWindowHeight));
}

void drawImguiDockingPreview()
{
    ImGui::PushStyleColor(ImGuiCol_WindowBg, {});
    ImGui::PushStyleColor(ImGuiCol_DockingEmptyBg, {});
    ImGui::DockSpaceOverViewport();
    ImGui::PopStyleColor(2);
}

void setImGuiWindowsTransparent()
{
    auto& style = ImGui::GetStyle();
    ImVec4* colors = style.Colors;

    const ImVec4 bgColor = ImVec4(0.1f, 0.1f, 0.1f, 0.5f);
    colors[ImGuiCol_WindowBg] = bgColor;
    colors[ImGuiCol_ChildBg] = bgColor;
    colors[ImGuiCol_TitleBg] = bgColor;
}

void testResolutions(SDL_Window* window)
{
    if (s_isImGuiOpen)
    {
        return;
    }

    if (_wasKeyPressedThisFrame(SDL_SCANCODE_1))
    {
        SDL_SetWindowSize(window, 960, 540);
        s_currentRenderScale = 3;
    }

    if (_wasKeyPressedThisFrame(SDL_SCANCODE_2))
    {
        SDL_SetWindowSize(window, k_displayWindowWidth, k_displayWindowHeight);
        s_currentRenderScale = 4;
    }

    if (_wasKeyPressedThisFrame(SDL_SCANCODE_3))
    {
        SDL_SetWindowSize(window, 1920, 1080);
        s_currentRenderScale = 6;
    }

    if (_wasKeyPressedThisFrame(SDL_SCANCODE_4))
    {
        s_isWindowFullscreen = !s_isWindowFullscreen;
        SDL_SetWindowFullscreen(window, s_isWindowFullscreen);
    }

    if (_wasKeyPressedThisFrame(SDL_SCANCODE_5))
    {
        toggleVSync(window);
    }
}