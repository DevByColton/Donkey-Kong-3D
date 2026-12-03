#ifndef SPRITE_H
#define SPRITE_H

struct Sprite
{
    RenderData renderData = {};
    ModelViewProjectionData mvpData = {};
    Texture2D texture = {};
    Transform transform = {};
};

// TODO: Make this generic sprite creation
internal_link Sprite
CreateSprite(ID3D11Device* device, Shaders* shaders)
{	
	Sprite sprite = {};

	Texture2D texture = GenerateTexture(device, 0, "WoodContainer.jpg", "AwesomeFace.png");

	// TODO: Probably need a better way to check validity?
	if (texture.source)
	{
		sprite.texture = texture;

		sprite.transform.position = DirectX::XMFLOAT3(0.f, 0.f, 0.f);
		sprite.transform.scale = DirectX::XMFLOAT3(1.f, 1.f, 1.f);
		sprite.transform.rotation = DirectX::XMFLOAT3(0.f, 0.f, 0.f);

		float width = (float)sprite.texture.width;
		float height = (float)sprite.texture.height;
		float halfWidth = 0.5f*width;
		float halfHeight = 0.5f*height;

		SpriteVertex verticies[] =
		{
			{DirectX::XMFLOAT3(halfWidth, halfHeight, 1.f), DirectX::XMFLOAT3(1.f, 1.f, 1.f), DirectX::XMFLOAT2(1.f, 0.f)},
			{DirectX::XMFLOAT3(halfWidth, -halfHeight, 1.f), DirectX::XMFLOAT3(1.f, 1.f, 1.f), DirectX::XMFLOAT2(1.f, 1.f)},
			{DirectX::XMFLOAT3(-halfWidth, -halfHeight, 1.f), DirectX::XMFLOAT3(1.f, 1.f, 1.f), DirectX::XMFLOAT2(0.f, 1.f)},
			{DirectX::XMFLOAT3(-halfWidth, halfHeight, 1.f), DirectX::XMFLOAT3(1.f, 1.f, 1.f), DirectX::XMFLOAT2(0.f, 0.f)},
		};

		unsigned short indices[] = 
		{
			0,1,2,
			0,2,3,
		};

		CreateVertexBuffer(device, verticies, sizeof(SpriteVertex), ARRAYSIZE(verticies), &sprite.renderData);
		CreateIndexBuffer(device, indices, ARRAYSIZE(indices), &sprite.renderData);
		CreateConstantBuffer(device, &sprite.renderData.modelViewProjectionBuffer, sizeof(ModelViewProjectionData));

		sprite.renderData.stride = sizeof(SpriteVertex);
		sprite.renderData.offset = 0;
		sprite.renderData.vertexShader = shaders->textureVertexShader.shader;
		sprite.renderData.inputLayout = shaders->textureVertexShader.inputLayout;
		sprite.renderData.pixelShader = shaders->baseTexturePixelShader;
	}

	return sprite;
}

internal_link void
UpdateRenderSprite(Sprite* sprite, Camera* camera, D3DResource* d3dResource)
{
	DirectX::FXMMATRIX model = CacluateModel(&sprite->transform);
	DirectX::XMMATRIX modelView = DirectX::XMMatrixMultiply(DirectX::XMMatrixIdentity(), model);
	DirectX::XMMATRIX mvp = DirectX::XMMatrixMultiply(camera->orthographicProjection, modelView);
	DirectX::XMStoreFloat4x4(&sprite->mvpData.mvp, mvp);
	D3DRender(d3dResource->context, &sprite->renderData, &sprite->mvpData, &sprite->texture);
}

#endif // SPRITE_H