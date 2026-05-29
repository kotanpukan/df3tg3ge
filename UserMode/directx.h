#pragma once
#include <d3d11.h>
#include <d3d9types.h>

struct Vertex
{
    float x, y, z;
    D3DCOLOR color;
};

class D3DRenderer
{
public:
    ID3D11Device* device = nullptr;
    ID3D11DeviceContext* context = nullptr;

    void Init(ID3D11Device* dev, ID3D11DeviceContext* ctx)
    {
        device = dev;
        context = ctx;
    }

    void DrawLine(float x1, float y1, float x2, float y2, D3DCOLOR color);
    void DrawRect(float x, float y, float w, float h, D3DCOLOR color);
    void DrawFilledRect(float x, float y, float w, float h, D3DCOLOR color);
};

extern D3DRenderer g_Renderer;