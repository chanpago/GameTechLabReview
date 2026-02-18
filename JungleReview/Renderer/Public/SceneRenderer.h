#pragma once


struct FRHIDevice;
struct FShader;
class UStaticMeshComponent;

struct FSceneRenderer
{
    FSceneRenderer(FRHIDevice* InDevice);

    ~FSceneRenderer();

    void BeginFrame();

    void PrepareShader(FShader& InShader);

    void OMSetBlendState(bool bIsChecked);

    void UpdateConstantBuffer(const FMatrix& ModelMatrix, const FMatrix& ViewMatrix, const FMatrix& ProjMatrix);
    
    void DrawIndexedPrimitiveComponent(UStaticMeshComponent* MeshComp);

    void EndFrame();

    FRHIDevice*&const  GetRHIDevice() { return RHIDevice; }

    FRHIDevice* RHIDevice;
};