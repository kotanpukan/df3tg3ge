#include "directx.h"

void D3DRenderer::DrawLine(float x1, float y1, float x2, float y2, D3DCOLOR color)
{
    Vertex verts[2] = {
        { x1, y1, 0.0f, color },
        { x2, y2, 0.0f, color }
    };

    UINT stride = sizeof(Vertex);
    UINT offset = 0;
    ID3D11Buffer* vb = nullptr;

    D3D11_BUFFER_DESC bd = {};
    bd.Usage = D3D11_USAGE_DYNAMIC;
    bd.ByteWidth = sizeof(verts);
    bd.BindFlags = D3D11_BIND_VERTEX_BUFFER;
    bd.CPUAccessFlags = D3D11_CPU_ACCESS_WRITE;

    D3D11_SUBRESOURCE_DATA data = {};
    data.pSysMem = verts;

    if (SUCCEEDED(device->CreateBuffer(&bd, &data, &vb)))
    {
        context->IASetVertexBuffers(0, 1, &vb, &stride, &offset);
        context->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_LINELIST);
        context->Draw(2, 0);
        vb->Release();
    }
}

void D3DRenderer::DrawRect(float x, float y, float w, float h, D3DCOLOR color)
{
    DrawLine(x, y, x + w, y, color);
    DrawLine(x + w, y, x + w, y + h, color);
    DrawLine(x + w, y + h, x, y + h, color);
    DrawLine(x, y + h, x, y, color);
}

void D3DRenderer::DrawFilledRect(float x, float y, float w, float h, D3DCOLOR color)
{
    Vertex verts[4] = {
        { x, y, 0.0f, color },
        { x + w, y, 0.0f, color },
        { x, y + h, 0.0f, color },
        { x + w, y + h, 0.0f, color }
    };

    UINT stride = sizeof(Vertex);
    UINT offset = 0;
    ID3D11Buffer* vb = nullptr;

    D3D11_BUFFER_DESC bd = {};
    bd.Usage = D3D11_USAGE_DYNAMIC;
    bd.ByteWidth = sizeof(verts);
    bd.BindFlags = D3D11_BIND_VERTEX_BUFFER;
    bd.CPUAccessFlags = D3D11_CPU_ACCESS_WRITE;

    D3D11_SUBRESOURCE_DATA data = {};
    data.pSysMem = verts;

    if (SUCCEEDED(device->CreateBuffer(&bd, &data, &vb)))
    {
        context->IASetVertexBuffers(0, 1, &vb, &stride, &offset);
        context->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLESTRIP);
        context->Draw(4, 0);
        vb->Release();
    }
}

D3DRenderer g_Renderer;