#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Pawn.h"
#include "CommanderPawn.generated.h"

class USceneComponent;
class USpringArmComponent;
class UCameraComponent;
class UInputAction;
struct FInputActionValue;

UCLASS()
class MYPROJECT_API ACommanderPawn : public APawn
{
	GENERATED_BODY()
public:
	ACommanderPawn();
protected:
	// 게임 시작 시 초기 위치 설정
	virtual void BeginPlay() override;
	
	// 지휘카메라 초기 위치 태그
	UPROPERTY(EditDefaultsOnly, Category = "Commander|Camera")
	FName CameraStartTag = TEXT("CommandCenter");
	
	// 지휘 카메라 초기 위치 설정
	void InitializeCameraPosition();
	
	// 지휘 Pawn의 기준 위치
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Commander|Components")
	TObjectPtr<USceneComponent> SceneRoot;
	
	// 지휘 카메라 거리 및 각도 관리
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Commander|Components")
	TObjectPtr<USpringArmComponent> CameraBoom;

	// 지휘 모드 카메라
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Commander|Components")
	TObjectPtr<UCameraComponent> CommandCamera;
	
	// 지휘 카메라 이동 입력
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Commander|Input")
	TObjectPtr<UInputAction> CameraMoveAction;

	// 지휘 카메라 이동 속도
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Commander|Movement", meta = (ClampMin = "0.0"))
	float CameraMoveSpeed = 2000.f;
	
	// 카메라 확대 및 축소 속도
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Commander|Zoom", meta = (ClampMin = "0.0"))
	float CameraZoomSpeed = 300.f;

	// 카메라 최소 거리
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Commander|Zoom", meta = (ClampMin = "1.0"))
	float MinZoomDistance = 1000.f;

	// 카메라 최대 거리
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Commander|Zoom", meta = (ClampMin = "1.0"))
	float MaxZoomDistance = 8000.f;
	
	// 지휘 카메라 확대 및 축소 입력
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Commander|Input")
	TObjectPtr<UInputAction> CameraZoomAction;
	
	// 입력 액션 바인딩
	virtual void SetupPlayerInputComponent(UInputComponent* PlayerInputComponent) override;

	// 지휘 카메라 이동 처리
	void MoveCamera(const FInputActionValue& Value);
	
	// 지휘 카메라 확대 및 축소 처리
	void ZoomCamera(const FInputActionValue& Value);
};
