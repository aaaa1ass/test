#include "CommanderPawn.h"
#include "Components/SceneComponent.h"
#include "GameFramework/SpringArmComponent.h"
#include "Camera/CameraComponent.h"
#include "Kismet/GameplayStatics.h"
#include "Engine/TargetPoint.h"
#include "EnhancedInputComponent.h"
#include "InputAction.h"
#include "InputActionValue.h"
#include "Engine/World.h"

void ACommanderPawn::BeginPlay()
{
	Super::BeginPlay();

	InitializeCameraPosition();
}

ACommanderPawn::ACommanderPawn()
{
	PrimaryActorTick.bCanEverTick = false;
	
	// 루트 컴포넌트 생성
	SceneRoot = CreateDefaultSubobject<USceneComponent>(TEXT("SceneRoot"));
	SetRootComponent(SceneRoot);
	
	// 지휘용 카메라 생성
	CameraBoom = CreateDefaultSubobject<USpringArmComponent>(TEXT("CameraBoom"));
	CameraBoom->SetupAttachment(SceneRoot);
	
	// 카메라 기본 거리
	CameraBoom->TargetArmLength = 5000.f;

	// 카메라 하향 각도
	CameraBoom->SetRelativeRotation(FRotator(-90.f, 0.f, 0.f));

	// 장애물에 의한 카메라 거리 변경 방지
	CameraBoom->bDoCollisionTest = false;

	// Controller 회전값 적용 방지
	CameraBoom->bUsePawnControlRotation = false;

	// 지휘 카메라 생성
	CommandCamera = CreateDefaultSubobject<UCameraComponent>(TEXT("CommandCamera"));
	CommandCamera->SetupAttachment(CameraBoom, USpringArmComponent::SocketName);
	CommandCamera->bUsePawnControlRotation = false;
}

void ACommanderPawn::InitializeCameraPosition()
{
	TArray<AActor*> FoundActors;

	UGameplayStatics::GetAllActorsOfClassWithTag(GetWorld(),ATargetPoint::StaticClass(),CameraStartTag,FoundActors);

	if (FoundActors.Num() > 0)
	{
		SetActorLocation(FoundActors[0]->GetActorLocation());
	}
}

void ACommanderPawn::SetupPlayerInputComponent(
	UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

	if (UEnhancedInputComponent* EnhancedInputComponent = Cast<UEnhancedInputComponent>(PlayerInputComponent))
	{
		if (CameraMoveAction)
		{
			EnhancedInputComponent->BindAction(CameraMoveAction,ETriggerEvent::Triggered,this, &ACommanderPawn::MoveCamera);
		}
		if (CameraZoomAction)
		{
			EnhancedInputComponent->BindAction(CameraZoomAction,ETriggerEvent::Triggered,this,&ACommanderPawn::ZoomCamera);
		}
	}
}

void ACommanderPawn::MoveCamera(
	const FInputActionValue& Value)
{
	if (!IsLocallyControlled())
	{
		return;
	}

	const FVector2D MovementVector = Value.Get<FVector2D>();
	const FVector MoveDirection = CommandCamera->GetUpVector().GetSafeNormal2D() * MovementVector.Y + CommandCamera->GetRightVector().GetSafeNormal2D() * MovementVector.X;
	const FVector MoveOffset = MoveDirection.GetClampedToMaxSize(1.f) * CameraMoveSpeed * GetWorld()->GetDeltaSeconds();
	AddActorWorldOffset(MoveOffset);
}

void ACommanderPawn::ZoomCamera(const FInputActionValue& Value)
{
	if (!IsLocallyControlled() || !CameraBoom)
	{
		return;
	}

	const float ZoomInput = Value.Get<float>();

	const float NewArmLength = CameraBoom->TargetArmLength - ZoomInput * CameraZoomSpeed;

	CameraBoom->TargetArmLength = FMath::Clamp(NewArmLength,MinZoomDistance,MaxZoomDistance);
}
