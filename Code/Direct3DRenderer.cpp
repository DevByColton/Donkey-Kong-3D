internal_link void
D3DSetCullBack(D3DResource* d3dResource)
{
	D3D11_RASTERIZER_DESC rasterizerDescription = {};
	d3dResource->rasterizerState->GetDesc(&rasterizerDescription);

	rasterizerDescription.CullMode = D3D11_CULL_BACK;

	d3dResource->device->CreateRasterizerState(&rasterizerDescription, &d3dResource->rasterizerState);
	d3dResource->context->RSSetState(d3dResource->rasterizerState);
}

internal_link void
D3DSetCullNone(D3DResource* d3dResource)
{
	D3D11_RASTERIZER_DESC rasterizerDescription = {};
	d3dResource->rasterizerState->GetDesc(&rasterizerDescription);

	rasterizerDescription.CullMode = D3D11_CULL_NONE;
	
	d3dResource->device->CreateRasterizerState(&rasterizerDescription, &d3dResource->rasterizerState);
	d3dResource->context->RSSetState(d3dResource->rasterizerState);
}

internal_link void
D3DSetRasterizerWireframeMode(D3DResource* d3dResource)
{
	D3D11_RASTERIZER_DESC rasterizerDescription = {};
	d3dResource->rasterizerState->GetDesc(&rasterizerDescription);

	if (rasterizerDescription.FillMode != D3D11_FILL_WIREFRAME)
	{
		rasterizerDescription.FillMode = D3D11_FILL_WIREFRAME;
		d3dResource->device->CreateRasterizerState(&rasterizerDescription, &d3dResource->rasterizerState);
		d3dResource->context->RSSetState(d3dResource->rasterizerState);
	}
}

internal_link void
D3DSetRasterizerSolidMode(D3DResource* d3dResource)
{
	D3D11_RASTERIZER_DESC rasterizerDescription = {};
	d3dResource->rasterizerState->GetDesc(&rasterizerDescription);

	if (rasterizerDescription.FillMode != D3D11_FILL_SOLID)
	{
		rasterizerDescription.FillMode = D3D11_FILL_SOLID;
		d3dResource->device->CreateRasterizerState(&rasterizerDescription, &d3dResource->rasterizerState);
		d3dResource->context->RSSetState(d3dResource->rasterizerState);
	}
}

internal_link HRESULT
D3DConfigureBackBuffer(D3DResource* d3dResource)
{
	//
	// NOTE: Create the back buffer
	//
	HRESULT result = d3dResource->dxgiSwapChain->GetBuffer(0, __uuidof(ID3D11Texture2D), (void**)&d3dResource->backBuffer);
	ASSERT_OK(result, "Cannot create the back buffer");

	//
	// NOTE: Create the render target
	//
	result = d3dResource->device->CreateRenderTargetView(d3dResource->backBuffer, 0, (ID3D11RenderTargetView**)&d3dResource->renderTarget);
	ASSERT_OK(result, "Cannot create the render target");
	d3dResource->backBuffer->GetDesc(&d3dResource->backBufferDescription);

	//
	// NOTE: Create the depth stencil
	//
	CD3D11_TEXTURE2D_DESC depthStencil(
	    DXGI_FORMAT_D24_UNORM_S8_UINT,
	    (UINT)d3dResource->backBufferDescription.Width,
	    (UINT)d3dResource->backBufferDescription.Height,
	    1, // This depth stencil view has only one texture.
	    1, // Use a single mipmap level.
	    D3D11_BIND_DEPTH_STENCIL
	);
	result = d3dResource->device->CreateTexture2D(&depthStencil, 0, &d3dResource->depthStencil);
	ASSERT_OK(result, "Cannot create the depth stencil");

	//
	// NOTE: Create depth stencil view
	//
	CD3D11_DEPTH_STENCIL_VIEW_DESC depthStencilView(D3D11_DSV_DIMENSION_TEXTURE2D);
	result = d3dResource->device->CreateDepthStencilView(d3dResource->depthStencil, &depthStencilView, &d3dResource->depthStencilView);
	ASSERT_OK(result, "Cannot create the depth stencil view");

	//
	// NOTE: Depth stencil state
	//
	D3D11_DEPTH_STENCIL_DESC depthStencilDescription;
	ZeroMemory(&depthStencilDescription, sizeof(D3D11_DEPTH_STENCIL_DESC));
	depthStencilDescription.DepthEnable = true;
	depthStencilDescription.DepthWriteMask = D3D11_DEPTH_WRITE_MASK_ALL;
	depthStencilDescription.DepthFunc = D3D11_COMPARISON_LESS;
	depthStencilDescription.StencilEnable = false;
	depthStencilDescription.StencilReadMask = D3D11_DEFAULT_STENCIL_READ_MASK;
	depthStencilDescription.StencilWriteMask = D3D11_DEFAULT_STENCIL_WRITE_MASK;
	depthStencilDescription.FrontFace.StencilFunc = D3D11_COMPARISON_ALWAYS;
	depthStencilDescription.BackFace.StencilFunc = D3D11_COMPARISON_ALWAYS;
	depthStencilDescription.FrontFace.StencilDepthFailOp = D3D11_STENCIL_OP_KEEP;
	depthStencilDescription.BackFace.StencilDepthFailOp = D3D11_STENCIL_OP_KEEP;
	depthStencilDescription.FrontFace.StencilPassOp = D3D11_STENCIL_OP_KEEP;
	depthStencilDescription.BackFace.StencilPassOp = D3D11_STENCIL_OP_KEEP;
	depthStencilDescription.FrontFace.StencilFailOp = D3D11_STENCIL_OP_KEEP;
	depthStencilDescription.BackFace.StencilFailOp = D3D11_STENCIL_OP_KEEP;
	result = d3dResource->device->CreateDepthStencilState(&depthStencilDescription, &d3dResource->depthStencilState);
	ASSERT_OK(result, "Cannot create the depth stencil state");

	//
	// NOTE: Create the viewport
	//
	ZeroMemory(&d3dResource->viewport, sizeof(D3D11_VIEWPORT));
	d3dResource->viewport.Height = (float)d3dResource->backBufferDescription.Height;
	d3dResource->viewport.Width = (float)d3dResource->backBufferDescription.Width;
	d3dResource->viewport.MinDepth = 0;
	d3dResource->viewport.MaxDepth = 1;

	//
	// NOTE: Set the viewport on the context
	//
	d3dResource->context->RSSetViewports(1, &d3dResource->viewport);

	return result;
}

internal_link HRESULT
D3DInitialize(D3DResource* d3dResource)
{
	D3D_FEATURE_LEVEL featureLevels[] = {
	    D3D_FEATURE_LEVEL_11_1,
	    D3D_FEATURE_LEVEL_11_0,
	    D3D_FEATURE_LEVEL_10_1,
	    D3D_FEATURE_LEVEL_10_0,
	    D3D_FEATURE_LEVEL_9_3,
	    D3D_FEATURE_LEVEL_9_2,
	    D3D_FEATURE_LEVEL_9_1
	};

	d3dResource->deviceFlags = D3D11_CREATE_DEVICE_BGRA_SUPPORT;

#if DEBUG
	d3dResource->deviceFlags |= D3D11_CREATE_DEVICE_DEBUG;
#endif

	HRESULT result = D3D11CreateDevice(
    	0,
    	D3D_DRIVER_TYPE_HARDWARE,
    	0,
    	d3dResource->deviceFlags,
    	featureLevels,
    	ARRAYSIZE(featureLevels),
    	D3D11_SDK_VERSION,
    	&d3dResource->device,
    	&d3dResource->featureLevel,
    	&d3dResource->context
    );
    ASSERT_OK(result, "Cannot create the D3 device");

    D3D11_RASTERIZER_DESC rasterizerDescription;
    ZeroMemory(&rasterizerDescription, sizeof(D3D11_RASTERIZER_DESC));
    rasterizerDescription.FillMode = D3D11_FILL_SOLID;
    rasterizerDescription.CullMode = D3D11_CULL_BACK;
    rasterizerDescription.FrontCounterClockwise = true;
    rasterizerDescription.DepthBias = 0;
    rasterizerDescription.SlopeScaledDepthBias = 0.f;
    rasterizerDescription.DepthBiasClamp = 0.f;
    rasterizerDescription.DepthClipEnable = false;
    rasterizerDescription.ScissorEnable = false;
    rasterizerDescription.MultisampleEnable = false;
    rasterizerDescription.AntialiasedLineEnable = false;
    d3dResource->device->CreateRasterizerState(&rasterizerDescription, &d3dResource->rasterizerState);
    d3dResource->context->RSSetState(d3dResource->rasterizerState);

    return result;
}

internal_link HRESULT
D3DCreateSwapChain(D3DResource* d3dResource, HWND window)
{
	DXGI_SWAP_CHAIN_DESC1 dxgiDescription;
	ZeroMemory(&dxgiDescription, sizeof(DXGI_SWAP_CHAIN_DESC1));
	dxgiDescription.Width = 0;
	dxgiDescription.Height = 0;
	dxgiDescription.Format = DXGI_FORMAT_B8G8R8A8_UNORM;
	dxgiDescription.Stereo = FALSE;
	dxgiDescription.SampleDesc.Count = 1;
	dxgiDescription.SampleDesc.Quality = 0;
	dxgiDescription.BufferUsage = DXGI_USAGE_RENDER_TARGET_OUTPUT;
	dxgiDescription.BufferCount = 2;
	dxgiDescription.Scaling = DXGI_SCALING_NONE;
	dxgiDescription.SwapEffect = DXGI_SWAP_EFFECT_FLIP_SEQUENTIAL;
	dxgiDescription.AlphaMode = DXGI_ALPHA_MODE_UNSPECIFIED;

	DXGI_SWAP_CHAIN_FULLSCREEN_DESC dxgiFullScreenDescription;
	ZeroMemory(&dxgiFullScreenDescription, sizeof(DXGI_SWAP_CHAIN_FULLSCREEN_DESC));
	dxgiFullScreenDescription.RefreshRate.Numerator = 0;
	dxgiFullScreenDescription.RefreshRate.Denominator = 1;
	dxgiFullScreenDescription.ScanlineOrdering = DXGI_MODE_SCANLINE_ORDER_UNSPECIFIED;
	dxgiFullScreenDescription.Scaling = DXGI_MODE_SCALING_UNSPECIFIED;
	dxgiFullScreenDescription.Windowed = FALSE;

	IDXGIDevice* dxgiDevice = {0};
	HRESULT result = d3dResource->device->QueryInterface(__uuidof(IDXGIDevice), (void **)&dxgiDevice);
	ASSERT_OK(result, "Cannot create dxgiDevice");

	//
	// NOTE: Get the adapter
	//
	IDXGIAdapter* dxgiAdapter = {0};
	result = dxgiDevice->GetAdapter(&dxgiAdapter);
	ASSERT_OK(result, "Cannot create dxgiAdapter");

	//
	// NOTE: Create the swap chain
	//
	IDXGIFactory2* dxgiFactory = {0};
	dxgiAdapter->GetParent(IID_PPV_ARGS(&dxgiFactory));
	result = dxgiFactory->CreateSwapChainForHwnd(
		d3dResource->device,
		window,
		&dxgiDescription,
		&dxgiFullScreenDescription,
		NULL, 
		&d3dResource->dxgiSwapChain
	);
	ASSERT_OK(result, "Cannot create dxgiSwapChain");

	D3DConfigureBackBuffer(d3dResource);

	return result;
}

inline void
D3DReleaseBackBuffer(D3DResource* d3dResource)
{
	d3dResource->context->Flush();
	d3dResource->renderTarget->Release();
	d3dResource->backBuffer->Release();
	d3dResource->depthStencilView->Release();
	d3dResource->depthStencil->Release();
}

internal_link void
ResizeBackBuffer(D3DResource* d3dResource)
{
	D3DReleaseBackBuffer(d3dResource);

	HRESULT result = d3dResource->dxgiSwapChain->ResizeBuffers(
		0, 
		d3dResource->desiredBufferWidth, 
		d3dResource->desiredBufferHeight, 
		DXGI_FORMAT_UNKNOWN,
		0
	);
	ASSERT_OK(result, "Unable to resize back buffer\n");

	result = D3DConfigureBackBuffer(d3dResource);
	ASSERT_OK(result, "Unable to configure back buffer");

	d3dResource->bufferNeedsResize = false;
	d3dResource->desiredBufferWidth = 0;
	d3dResource->desiredBufferHeight = 0;
	OutputDebugStringA("Finished ResizeBackBuffer \n");
}

internal_link void
D3DGoExclusiveFullscreen(D3DResource* d3dResource)
{
	BOOL isFullscreen;
	d3dResource->dxgiSwapChain->GetFullscreenState(&isFullscreen, 0);
	
	if (!isFullscreen && !d3dResource->bufferNeedsResize)
	{
		d3dResource->bufferNeedsResize = true;
		HRESULT result = d3dResource->dxgiSwapChain->SetFullscreenState(TRUE, NULL);
		ASSERT_OK(result, "Unable to SetFullscreenState to TRUE on dxgiSwapChain");

		ResizeBackBuffer(d3dResource);
	}
}

internal_link void
D3DGoWindowed(D3DResource* d3dResource)
{
	BOOL isFullscreen;
	d3dResource->dxgiSwapChain->GetFullscreenState(&isFullscreen, 0);

	if (isFullscreen && !d3dResource->bufferNeedsResize)
	{
		d3dResource->bufferNeedsResize = true;
		HRESULT result = d3dResource->dxgiSwapChain->SetFullscreenState(FALSE, NULL);
		ASSERT_OK(result, "Unable to SetFullscreenState to FALSE on dxgiSwapChain");

		ResizeBackBuffer(d3dResource);
	}
}

inline void
D3DClearRenderTarget(D3DResource* d3dResource, Vector4 color)
{
	ID3D11DeviceContext* context = d3dResource->context;
	ID3D11RenderTargetView* renderTarget = d3dResource->renderTarget;
	ID3D11DepthStencilView* depthStencilView = d3dResource->depthStencilView;

	context->ClearRenderTargetView(renderTarget, color.e);
	context->ClearDepthStencilView(depthStencilView, D3D11_CLEAR_DEPTH | D3D11_CLEAR_STENCIL, 1.f, 0);
	context->OMSetRenderTargets(1, &renderTarget, depthStencilView);
	context->OMSetDepthStencilState(d3dResource->depthStencilState, 0);
}

internal_link void
D3DRender(ID3D11DeviceContext* context, RenderData* renderData, void* modelViewProjectionData, Texture2D* texture = 0)
{
	//
	// NOTE: Input-Assembler (IA) stage
	//
    context->IASetVertexBuffers(0, 1, &renderData->vertexBuffer, &renderData->stride, &renderData->offset);
    context->IASetIndexBuffer(renderData->indexBuffer, DXGI_FORMAT_R16_UINT, 0);
    context->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST);
    context->IASetInputLayout(renderData->inputLayout);

    //
    // NOTE: Vertex shader stage
    //
    context->VSSetShader(renderData->vertexShader, 0, 0);
    context->UpdateSubresource(renderData->modelViewProjectionBuffer, 0, 0, modelViewProjectionData, 0, 0);
    context->VSSetConstantBuffers(0, 1, &renderData->modelViewProjectionBuffer);

    //
    // NOTE: Pixel shader stage
    //
    context->PSSetShader(renderData->pixelShader, 0, 0);
    if (texture)
    {
    	context->PSSetShaderResources(0, 1, &texture->view);
    	context->PSSetSamplers(0, 1, &texture->sampler);
    	context->OMSetBlendState(texture->blend, NULL, 0xFFFFFFFF);
    }

    //
    // NOTE: Do the actual draw
    //
    context->DrawIndexed(renderData->indexCount, 0, 0);
}

internal_link void
D3DPresent(D3DResource* d3dResource)
{
	//
	// NOTE: Presenting with vsync enabled
	//
	const DXGI_PRESENT_PARAMETERS presentParams = {};
	d3dResource->dxgiSwapChain->Present1(1, 0, &presentParams);
}

internal_link void
D3DReleaseAllResources(D3DResource* d3dResource)
{
	d3dResource->context->ClearState();
	d3dResource->context->Flush();
	d3dResource->renderTarget->Release();
	d3dResource->depthStencilView->Release();
	d3dResource->depthStencil->Release();
	d3dResource->backBuffer->Release();
	d3dResource->context->Release();
	d3dResource->device->Release();
	d3dResource->dxgiSwapChain->Release();
}

internal_link void
CreateVertexBuffer(ID3D11Device* device, void* verticies, unsigned int vertexSize, unsigned int vertexCount, RenderData* renderData)
{
	CD3D11_BUFFER_DESC vertexBufferDescription(vertexSize * vertexCount, D3D11_BIND_VERTEX_BUFFER);
	
	D3D11_SUBRESOURCE_DATA vertexData;
	ZeroMemory(&vertexData, sizeof(D3D11_SUBRESOURCE_DATA));
	vertexData.pSysMem = verticies;
	vertexData.SysMemPitch = 0;
	vertexData.SysMemSlicePitch = 0;

	HRESULT result = device->CreateBuffer(&vertexBufferDescription, &vertexData, &renderData->vertexBuffer);
	ASSERT_OK(result, "Unable to create vertex buffer");
}

internal_link void
CreateIndexBuffer(ID3D11Device* device, unsigned short indices[], unsigned int indexCount, RenderData* renderData)
{
	renderData->indexCount = indexCount;

	CD3D11_BUFFER_DESC indexBufferDescription(sizeof(unsigned short) * indexCount, D3D11_BIND_INDEX_BUFFER);

	D3D11_SUBRESOURCE_DATA indexData;
	ZeroMemory(&indexData, sizeof(D3D11_SUBRESOURCE_DATA));
	indexData.pSysMem = indices;
    indexData.SysMemPitch = 0;
    indexData.SysMemSlicePitch = 0;

    HRESULT result = device->CreateBuffer(&indexBufferDescription, &indexData, &renderData->indexBuffer);
    ASSERT_OK(result, "Unable to create index buffer");
}

internal_link void
CreateConstantBuffer(ID3D11Device* device, ID3D11Buffer** constantBuffer, UINT size)
{
	CD3D11_BUFFER_DESC constantBufferDescription(size, D3D11_BIND_CONSTANT_BUFFER);
	HRESULT result = device->CreateBuffer(&constantBufferDescription, 0, constantBuffer);
	ASSERT_OK(result, "Unable to create constant buffer");
}

internal_link void
CreateVertexShaderFromFile(ID3D11Device* device, VertexShader* vertexShader, const char* vertexShaderFilename,
						   D3D11_INPUT_ELEMENT_DESC inputAssemblerDescription[], unsigned int inputAssemblerDescriptionCount)
{
	assert(vertexShaderFilename);

	size_t destSize = 4096;
	size_t bytesRead = 0;
	FILE* vertexShaderFile = {0};

	errno_t openFileResult = fopen_s(&vertexShaderFile, vertexShaderFilename, "rb");
	if (openFileResult == 0)
	{
		BYTE* bytes = (BYTE*)malloc(destSize * sizeof(BYTE));
		bytesRead = fread_s(bytes, destSize, 1, 4096, vertexShaderFile);

		HRESULT result = device->CreateVertexShader(bytes, bytesRead, 0, &vertexShader->shader);
		ASSERT_OK(result, "Unable to create vertex shader");

		result = device->CreateInputLayout(
			inputAssemblerDescription, 
			inputAssemblerDescriptionCount, 
			bytes, 
			bytesRead, 
			&vertexShader->inputLayout
		);
		
		free(bytes);
		fclose(vertexShaderFile);

		ASSERT_OK(result, "Unable to create vertex input layout");
	}
}

internal_link void
CreateGeometryShader(ID3D11Device* device, ID3D11GeometryShader** geometryShader, const char* fileName)
{
	assert(fileName);

	size_t destSize = 4096;
	size_t bytesRead = 0;
	FILE* shaderFile = {0};

	errno_t openFileResult = fopen_s(&shaderFile, fileName, "rb");
	assert(openFileResult == 0);

	BYTE* bytes = (BYTE*)malloc(destSize * sizeof(BYTE));
	bytesRead = fread_s(bytes, destSize, 1, destSize, shaderFile);

	HRESULT result = device->CreateGeometryShader(bytes, bytesRead, 0, geometryShader);
	ASSERT_OK(result, "Unable to create geometry shader");
	
	free(bytes);
	fclose(shaderFile);
}

internal_link void
CreatePixelShaderFromFile(ID3D11Device* device, ID3D11PixelShader** pixelShader, const char* pixelShaderFilename)
{
	assert(pixelShaderFilename);

	size_t destSize = 8192;
	size_t bytesRead = 0;
	FILE* pixelShaderFile = {0};

	errno_t openFileResult = fopen_s(&pixelShaderFile, pixelShaderFilename, "rb");
	assert(openFileResult == 0);

	BYTE* bytes = (BYTE*)malloc(destSize * sizeof(BYTE));
	bytesRead = fread_s(bytes, destSize, 1, destSize, pixelShaderFile);

	HRESULT result = device->CreatePixelShader(bytes, bytesRead, 0, pixelShader);
	ASSERT_OK(result, "Unable to create pixel shader");
	
	free(bytes);
	fclose(pixelShaderFile);
}

internal_link void
LoadAllShaders(ID3D11Device* device, Shaders* shaders)
{
	D3D11_INPUT_ELEMENT_DESC baseVertexShaderIADesc[] =
	{
	    { "POSITION", 0, DXGI_FORMAT_R32G32B32_FLOAT, 0, 0, D3D11_INPUT_PER_VERTEX_DATA, 0 },
	    { "COLOR", 0, DXGI_FORMAT_R32G32B32_FLOAT, 0, 12, D3D11_INPUT_PER_VERTEX_DATA, 0 }
	};
	CreateVertexShaderFromFile(
		device, 
		&shaders->baseVertexShader,
		"BaseVertexShader.cso",
		baseVertexShaderIADesc, 
		ARRAYSIZE(baseVertexShaderIADesc)
	);

	D3D11_INPUT_ELEMENT_DESC normalVertexShaderIADesc[] =
	{
	    { "POSITION", 0, DXGI_FORMAT_R32G32B32_FLOAT, 0, 0, D3D11_INPUT_PER_VERTEX_DATA, 0 },
	    { "NORMAL", 0, DXGI_FORMAT_R32G32B32_FLOAT, 0, 12, D3D11_INPUT_PER_VERTEX_DATA, 0 }
	};
	CreateVertexShaderFromFile(
		device, 
		&shaders->normalVertexShader,
		"NormalVertexShader.cso",
		normalVertexShaderIADesc, 
		ARRAYSIZE(normalVertexShaderIADesc)
	);

	D3D11_INPUT_ELEMENT_DESC textureVertexShaderIADesc[] =
	{
	    { "POSITION", 0, DXGI_FORMAT_R32G32B32_FLOAT, 0, 0, D3D11_INPUT_PER_VERTEX_DATA, 0 },
	    { "COLOR", 0, DXGI_FORMAT_R32G32B32_FLOAT, 0, 12, D3D11_INPUT_PER_VERTEX_DATA, 0 },
	    { "TEXCOORD", 0, DXGI_FORMAT_R32G32B32_FLOAT, 0, 24, D3D11_INPUT_PER_VERTEX_DATA, 0 }
	};
	CreateVertexShaderFromFile(
		device, 
		&shaders->textureVertexShader,
		"TextureVertexShader.cso",
		textureVertexShaderIADesc, 
		ARRAYSIZE(textureVertexShaderIADesc)
	);

	D3D11_INPUT_ELEMENT_DESC lightingVertexShaderIADesc[] =
	{
	    { "POSITION", 0, DXGI_FORMAT_R32G32B32_FLOAT, 0, 0, D3D11_INPUT_PER_VERTEX_DATA, 0 },
	    { "COLOR", 0, DXGI_FORMAT_R32G32B32_FLOAT, 0, 12, D3D11_INPUT_PER_VERTEX_DATA, 0 },
	    { "TEXCOORD", 0, DXGI_FORMAT_R32G32B32_FLOAT, 0, 24, D3D11_INPUT_PER_VERTEX_DATA, 0 },
	    { "NORMAL", 0, DXGI_FORMAT_R32G32B32_FLOAT, 0, 32, D3D11_INPUT_PER_VERTEX_DATA, 0 },
	    { "ROUGHNESS", 0, DXGI_FORMAT_R32G32B32_FLOAT, 0, 44, D3D11_INPUT_PER_VERTEX_DATA, 0 }
	};
	CreateVertexShaderFromFile(
		device, 
		&shaders->lightingVertexShader,
		"LightingVertexShader.cso",
		lightingVertexShaderIADesc, 
		ARRAYSIZE(lightingVertexShaderIADesc)
	);

	CreateGeometryShader(device, &shaders->normalGeometryShader, "NormalGeometryShader.cso");

	CreatePixelShaderFromFile(device, &shaders->basePixelShader, "BasePixelShader.cso");
	CreatePixelShaderFromFile(device, &shaders->singleColorPixelShader, "SingleColorPixelShader.cso");
	CreatePixelShaderFromFile(device, &shaders->lightingPixelShader, "LightingPixelShader.cso");
	CreatePixelShaderFromFile(device, &shaders->baseTexturePixelShader, "BaseTexturePixelShader.cso");
}

internal_link Texture2D
GenerateTexture(ID3D11Device* device, int flipVertically, const char* texture1FileName, const char* texture2FileName = 0)
{
	assert(texture1FileName);

	Texture2D texture = {};

	unsigned int textureArraySize = 0;
	unsigned char* stbTexture1Data = {0};
	unsigned char* stbTexture2Data = {0};

	stbi_set_flip_vertically_on_load(flipVertically);

	// NOTE: Load 4 channels RGBA becuase we are using DXGI_FORMAT_R8G8B8A8_UNORM
	stbTexture1Data = stbi_load(texture1FileName, &texture.width, &texture.height, &texture.numberOfColorChannels, 4);
	assert(stbTexture1Data);
	++textureArraySize;

	if (texture2FileName)
	{
		// TODO: This call to load is going to overwirte texture width and height, which is fine because I am using a texture 2D array
		// so the width and hieght of these need to be the same anyway. Just might want to add validation of some sort
		stbTexture2Data = stbi_load(texture2FileName, &texture.width, &texture.height, &texture.numberOfColorChannels, 4);
		assert(stbTexture2Data);
		++textureArraySize;
	}

	//
	// NOTE: Create the texture 2D
	//
	D3D11_TEXTURE2D_DESC textureDescription = {};
	textureDescription.Width = texture.width;
	textureDescription.Height = texture.height;
	textureDescription.ArraySize = textureArraySize;
	textureDescription.MipLevels = 1;
	textureDescription.Format = DXGI_FORMAT_R8G8B8A8_UNORM;
	textureDescription.SampleDesc.Count = 1;
	textureDescription.SampleDesc.Quality = 0;
	textureDescription.Usage = D3D11_USAGE_DEFAULT;
	textureDescription.BindFlags = D3D11_BIND_SHADER_RESOURCE;
	textureDescription.CPUAccessFlags = 0;
	textureDescription.MiscFlags = 0;

	unsigned int rowPitch = texture.width * 4;

	switch (textureArraySize)
	{
		case 1: 
		{
			D3D11_SUBRESOURCE_DATA textureData[1];
			ZeroMemory(&textureData, sizeof(D3D11_SUBRESOURCE_DATA));
			textureData[0].pSysMem = stbTexture1Data;
			textureData[0].SysMemPitch = rowPitch;
			textureData[0].SysMemSlicePitch = 0;

			HRESULT result = device->CreateTexture2D(&textureDescription, textureData, &texture.source);
			ASSERT_OK(result, "Unable to create texture");
		} break;

		case 2:
		{
			D3D11_SUBRESOURCE_DATA textureData[2];
			ZeroMemory(&textureData, sizeof(D3D11_SUBRESOURCE_DATA));
			textureData[0].pSysMem = stbTexture1Data;
			textureData[0].SysMemPitch = rowPitch;
			textureData[0].SysMemSlicePitch = 0;
			textureData[1].pSysMem = stbTexture2Data;
			textureData[1].SysMemPitch = rowPitch;
			textureData[1].SysMemSlicePitch = 0;

			HRESULT result = device->CreateTexture2D(&textureDescription, textureData, &texture.source);
			ASSERT_OK(result, "Unable to create texture");
		} break;
	}

	//
	// NOTE: Creat the shader resource
	//
	D3D11_SHADER_RESOURCE_VIEW_DESC resourceDescription = {};
	resourceDescription.Format = textureDescription.Format;
	resourceDescription.ViewDimension = D3D11_SRV_DIMENSION_TEXTURE2DARRAY;
	resourceDescription.Texture2DArray.MostDetailedMip = 0;
	resourceDescription.Texture2DArray.MipLevels = 1;
	resourceDescription.Texture2DArray.FirstArraySlice = 0;
	resourceDescription.Texture2DArray.ArraySize = textureDescription.ArraySize;

	HRESULT result = device->CreateShaderResourceView(texture.source, &resourceDescription, &texture.view);
	ASSERT_OK(result, "Unable to create shader resource");

	//
	// NOTE: Create the sampler state
	//
	D3D11_SAMPLER_DESC samplerDescription = {};
	samplerDescription.Filter = D3D11_FILTER_MIN_MAG_POINT_MIP_LINEAR;
	samplerDescription.AddressU = D3D11_TEXTURE_ADDRESS_CLAMP;
	samplerDescription.AddressV = D3D11_TEXTURE_ADDRESS_CLAMP;
	samplerDescription.AddressW = D3D11_TEXTURE_ADDRESS_CLAMP;
	samplerDescription.ComparisonFunc = D3D11_COMPARISON_NEVER;
	samplerDescription.MinLOD = 0.f;
	samplerDescription.MaxLOD = D3D11_FLOAT32_MAX;

	result = device->CreateSamplerState(&samplerDescription, &texture.sampler);
	ASSERT_OK(result, "Unable to create shader sample state");

	//
	// NOTE: Create the blend state
	//
	D3D11_BLEND_DESC blendDescription = {};
	blendDescription.RenderTarget[0].BlendEnable = TRUE;
	blendDescription.RenderTarget[0].SrcBlend = D3D11_BLEND_SRC_ALPHA;
	blendDescription.RenderTarget[0].DestBlend = D3D11_BLEND_INV_SRC_ALPHA;
	blendDescription.RenderTarget[0].BlendOp = D3D11_BLEND_OP_ADD;
	blendDescription.RenderTarget[0].SrcBlendAlpha = D3D11_BLEND_ONE;
	blendDescription.RenderTarget[0].DestBlendAlpha = D3D11_BLEND_ZERO;
	blendDescription.RenderTarget[0].BlendOpAlpha = D3D11_BLEND_OP_ADD;
	blendDescription.RenderTarget[0].RenderTargetWriteMask = D3D11_COLOR_WRITE_ENABLE_ALL;

	result = device->CreateBlendState(&blendDescription, &texture.blend);
	ASSERT_OK(result, "Unable to create blend description");

	stbi_image_free(stbTexture1Data);
	stbi_image_free(stbTexture2Data);

	return texture;
}

inline void
ScaleUniform(Transform* transform, float scale)
{
	transform->scale.x = scale;
	transform->scale.y = scale;
	transform->scale.z = scale;
}