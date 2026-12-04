#ifndef DIRECTX_H
#define DIRECTX_H

struct ModelViewProjectionData
{
    DirectX::XMFLOAT4X4 mvp = {};
};
static_assert((sizeof(ModelViewProjectionData) % 16) == 0, "ModelViewProjectionData size must be 16-byte aligned");

struct ModelViewProjectionNormalData
{
    DirectX::XMFLOAT4X4 mvp = {};
    DirectX::XMFLOAT4X4 model = {};
    DirectX::XMFLOAT4X4 normalModel = {};
};
static_assert((sizeof(ModelViewProjectionNormalData) % 16) == 0, "ModelViewProjectionNormalData size must be 16-byte aligned");

struct ModelViewNormalData
{
    DirectX::XMFLOAT4X4 model = {};
    DirectX::XMFLOAT4X4 view = {};
    DirectX::XMFLOAT4X4 projection = {};
    DirectX::XMFLOAT4X4 normalModelView = {};
};
static_assert((sizeof(ModelViewNormalData) % 16) == 0, "ModelViewNormalData size must be 16-byte aligned");

struct SingleColorData
{
    DirectX::XMFLOAT4 color = {};
};
static_assert((sizeof(SingleColorData) % 16) == 0, "SingleColorData size must be 16-byte aligned");

struct RenderData
{
    unsigned int stride = {};
    unsigned int offset = {};
    unsigned int indexCount = {};
    ID3D11Buffer* vertexBuffer = {0};
    ID3D11Buffer* indexBuffer = {0};
    ID3D11Buffer* modelViewProjectionBuffer = {0};
    ID3D11VertexShader* vertexShader = {0};
    ID3D11PixelShader* pixelShader = {0};
    ID3D11InputLayout* inputLayout = {0};
};

struct D3DResource
{
    UINT deviceFlags;
    D3D_FEATURE_LEVEL featureLevel;
    D3D11_VIEWPORT viewport;
    D3D11_TEXTURE2D_DESC backBufferDescription;
    
    ID3D11Device* device = {0};
    ID3D11DeviceContext* context = {0};
    IDXGISwapChain1* dxgiSwapChain = {0};

    ID3D11Texture2D* backBuffer = {0};
    ID3D11RenderTargetView* renderTarget = {0};

    ID3D11Texture2D* depthStencil = {0};
    ID3D11DepthStencilView* depthStencilView = {0};

    ID3D11DepthStencilState* depthStencilState = {0};
    ID3D11RasterizerState* rasterizerState = {0};

    bool bufferNeedsResize = false;
    unsigned int desiredBufferWidth = {};
    unsigned int desiredBufferHeight = {};
};

struct VertexShader
{
    ID3D11InputLayout* inputLayout = {0};
    ID3D11VertexShader* shader = {0};
};

struct Shaders
{
    VertexShader baseVertexShader = {};
    VertexShader normalVertexShader = {};
    VertexShader textureVertexShader = {};
    VertexShader lightingVertexShader = {};

    ID3D11GeometryShader* normalGeometryShader = {0};
    
    ID3D11PixelShader* basePixelShader = {0};
    ID3D11PixelShader* singleColorPixelShader = {0};
    ID3D11PixelShader* lightingPixelShader = {0};
    ID3D11PixelShader* baseTexturePixelShader = {0};
};

struct Texture2D
{
    int width = {};
    int height = {}; 
    int numberOfColorChannels = {};
    ID3D11Texture2D* source = {0};
    ID3D11ShaderResourceView* view = {0};
    ID3D11SamplerState* sampler = {0};
    ID3D11BlendState* blend = {0};
};

struct Transform
{
    DirectX::XMFLOAT3 position = {};
    DirectX::XMFLOAT3 rotation = {};
    DirectX::XMFLOAT3 scale = {};
};

struct BaseVertex
{
    DirectX::XMFLOAT3 position = {};
    DirectX::XMFLOAT3 color = {};
};

struct SpriteVertex
{
    DirectX::XMFLOAT3 position = {};
    DirectX::XMFLOAT3 color = {};
    DirectX::XMFLOAT2 texCoord = {};
};

struct Vertex
{
    DirectX::XMFLOAT3 position = {};
    DirectX::XMFLOAT3 normal = {};
    DirectX::XMFLOAT2 texCoord = {};
    DirectX::XMFLOAT3 color = {};
    float roughness = {};
};

struct VertexNormal
{
    DirectX::XMFLOAT3 position = {};
    DirectX::XMFLOAT3 normal = {};
};

// TODO: Can remove because this really only needs vector3s, getting colors from materials
// convert where this is used in mesh loading to just be vector3
struct VertexColor
{
    DirectX::XMFLOAT3 position = {};
    DirectX::XMFLOAT3 color = {};
};

#endif // DIRECTX_H