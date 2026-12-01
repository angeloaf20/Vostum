#ifndef RENDER_H
#define RENDER_H

struct render_globals_t
{
    IDXGIFactory7* factory;
    ID3D11Device5* device;
    ID3D11DeviceContext4* deviceContext;
    IDXGISwapChain4* swapchain;
};

extern render_globals_t RenderGlobals;

void R_Init();
void R_End();
void R_BeginFrame();
void R_EndFrame();

#endif
