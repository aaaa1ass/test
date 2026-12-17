// Copyright Epic Games, Inc. All Rights Reserved.
// Use of this file is governed by the Unreal Engine End User License Agreement in LICENSE.txt (https://www.unrealengine.com/eula), unless a custom license from Epic governs your use.

#include "MyProjectCharacter.h"
#include "Engine/LocalPlayer.h"
#include "Camera/CameraComponent.h"
#include "Components/CapsuleComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/SpringArmComponent.h"
#include "GameFramework/Controller.h"
#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "InputActionValue.h"
#include "MyProject.h"
#include "AIController.h"
#include "AITypes.h"
#include "Navigation/PathFollowingComponent.h"

AMyProjectCharacter::AMyProjectCharacter()
{
	// Set size for collision capsule
	GetCapsuleComponent()->InitCapsuleSize(42.f, 96.0f);
		
	// Don't rotate when the controller rotates. Let that just affect the camera.
	bUseControllerRotationPitch = false;
	bUseControllerRotationYaw = false;
	bUseControllerRotationRoll = false;

	// Configure character movement
	GetCharacterMovement()->bOrientRotationToMovement = true;
	GetCharacterMovement()->RotationRate = FRotator(0.0f, 500.0f, 0.0f);

	// Note: For faster iteration times these variables, and many more, can be tweaked in the Character Blueprint
	// instead of recompiling to adjust them
	GetCharacterMovement()->JumpZVelocity = 500.f;
	GetCharacterMovement()->AirControl = 0.35f;
	GetCharacterMovement()->MaxWalkSpeed = 500.f;
	GetCharacterMovement()->MinAnalogWalkSpeed = 20.f;
	GetCharacterMovement()->BrakingDecelerationWalking = 2000.f;
	GetCharacterMovement()->BrakingDecelerationFalling = 1500.0f;

	// Create a camera boom (pulls in towards the player if there is a collision)
	CameraBoom = CreateDefaultSubobject<USpringArmComponent>(TEXT("CameraBoom"));
	CameraBoom->SetupAttachment(RootComponent);
	CameraBoom->TargetArmLength = 400.0f;
	CameraBoom->bUsePawnControlRotation = true;

	// Create a follow camera
	FollowCamera = CreateDefaultSubobject<UCameraComponent>(TEXT("FollowCamera"));
	FollowCamera->SetupAttachment(CameraBoom, USpringArmComponent::SocketName);
	FollowCamera->bUsePawnControlRotation = false;

	// Note: The skeletal mesh and anim blueprint references on the Mesh component (inherited from Character) 
	// are set in the derived blueprint asset named ThirdPersonCharacter (to avoid direct content references in C++)
}

void AMyProjectCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	// Set up action bindings
	if (UEnhancedInputComponent* EnhancedInputComponent = Cast<UEnhancedInputComponent>(PlayerInputComponent)) {
		
		// Jumping
		EnhancedInputComponent->BindAction(JumpAction, ETriggerEvent::Started, this, &ACharacter::Jump);
		EnhancedInputComponent->BindAction(JumpAction, ETriggerEvent::Completed, this, &ACharacter::StopJumping);

		// Moving
		EnhancedInputComponent->BindAction(MoveAction, ETriggerEvent::Triggered, this, &AMyProjectCharacter::Move);
		EnhancedInputComponent->BindAction(MouseLookAction, ETriggerEvent::Triggered, this, &AMyProjectCharacter::Look);

		// Looking
		EnhancedInputComponent->BindAction(LookAction, ETriggerEvent::Triggered, this, &AMyProjectCharacter::Look);
	}
	else
	{
		UE_LOG(LogMyProject, Error, TEXT("'%s' Failed to find an Enhanced Input component! This template is built to use the Enhanced Input system. If you intend to use the legacy system, then you will need to update this C++ file."), *GetNameSafe(this));
	}
}

void AMyProjectCharacter::Move(const FInputActionValue& Value)
{
	// input is a Vector2D
	FVector2D MovementVector = Value.Get<FVector2D>();

	// route the input
	DoMove(MovementVector.X, MovementVector.Y);
}

void AMyProjectCharacter::Look(const FInputActionValue& Value)
{
	// input is a Vector2D
	FVector2D LookAxisVector = Value.Get<FVector2D>();

	// route the input
	DoLook(LookAxisVector.X, LookAxisVector.Y);
}

void AMyProjectCharacter::DoMove(float Right, float Forward)
{
	if (GetController() != nullptr)
	{
		// find out which way is forward
		const FRotator Rotation = GetController()->GetControlRotation();
		const FRotator YawRotation(0, Rotation.Yaw, 0);

		// get forward vector
		const FVector ForwardDirection = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::X);

		// get right vector 
		const FVector RightDirection = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::Y);

		// add movement 
		AddMovementInput(ForwardDirection, Forward);
		AddMovementInput(RightDirection, Right);
	}
}

void AMyProjectCharacter::DoLook(float Yaw, float Pitch)
{
	if (GetController() != nullptr)
	{
		// add yaw and pitch input to controller
		AddControllerYawInput(Yaw);
		AddControllerPitchInput(Pitch);
	}
}

void AMyProjectCharacter::DoJumpStart()
{
	// signal the character to jump
	Jump();
}

void AMyProjectCharacter::DoJumpEnd()
{
	// signal the character to stop jumping
	StopJumping();
}

bool AMyProjectCharacter::HasValidUnitIdentity() const
{
	return UnitID >= 0 && TeamID >= 0 && CommandingPlayerID >= 0;
}

bool AMyProjectCharacter::IsSameTeam(const AMyProjectCharacter* OtherUnit) const
{
	if (!IsValid(OtherUnit))
	{
		return false;
	}
	
	if (TeamID < 0 || OtherUnit->GetTeamID() < 0)
	{
		return false;
	}
	
	return TeamID == OtherUnit->GetTeamID();
}

bool AMyProjectCharacter::CanBeCommandedBy(int32 PlayerID) const
{
	if (!HasValidUnitIdentity()||PlayerID < 0)
	{
		return false;
	}
	return CommandingPlayerID == PlayerID;
}

bool AMyProjectCharacter::InitializeUnit(int32 InUnitID, int32 InTeamID, int32 InCommandingPlayerID)
{
	// 유효하지 않은 식별 정보 검사
	if (InUnitID < 0 || InTeamID < 0 || InCommandingPlayerID < 0)
	{
		return false;
	}
	
	UnitID = InUnitID;
	TeamID = InTeamID;
	CommandingPlayerID = InCommandingPlayerID;
	
	return true;
}

bool AMyProjectCharacter::ReceiveMoveOrder(int32 PlayerID, const FVector& Destination)
{
	if (!CanBeCommandedBy(PlayerID) || Destination.ContainsNaN())
	{
		return false;
	}

	FUnitOrder NewOrder;
	NewOrder.OrderID = CurrentOrder.OrderID + 1;
	NewOrder.OrderType = EUnitOrderType::Move;
	NewOrder.OrderState = EUnitOrderState::Pending;
	NewOrder.TargetLocation = Destination;

	CurrentOrder = NewOrder;

	UE_LOG(LogMyProject, Log, TEXT("UnitID=%d | OrderID=%d | Pending | Target=%s"), UnitID, CurrentOrder.OrderID, *Destination.ToString());

	return ExecuteMoveOrder();
}

bool AMyProjectCharacter::ExecuteMoveOrder()
{
	AAIController* AI = Cast<AAIController>(GetController());
	if (!AI)
	{
		CurrentOrder.OrderState = EUnitOrderState::Failed;
		UE_LOG(LogMyProject, Warning, TEXT("UnitID=%d | Controller=%s"),
			UnitID, *GetNameSafe(GetController()));
		return false;
	}
	
	UPathFollowingComponent* PathFollowing = AI->GetPathFollowingComponent();
	if (!IsValid(PathFollowing))
	{
		CurrentOrder.OrderState = EUnitOrderState::Failed;
		return false;
	}

	// 이전 명령의 종료 이벤트가 새 명령에 영향을 주지 않도록 정리
	UnbindMoveFinished();
	AI->StopMovement();

	FAIMoveRequest Request(CurrentOrder.TargetLocation);
	Request.SetUsePathfinding(true);
	Request.SetAllowPartialPath(false);
	Request.SetProjectGoalLocation(false);
	Request.SetAcceptanceRadius(CurrentOrder.AcceptanceRadius);
	Request.SetReachTestIncludesAgentRadius(false);

	const FPathFollowingRequestResult Result = AI->MoveTo(Request);

	switch (Result.Code)
	{
	case EPathFollowingRequestResult::RequestSuccessful:
		ActivePathFollowing = PathFollowing;
		ActiveMoveID = Result.MoveId;
		MoveFinishedHandle = PathFollowing->OnRequestFinished.AddUObject(this, &AMyProjectCharacter::HandleMoveFinished);
		CurrentOrder.OrderState = EUnitOrderState::Executing;
		UE_LOG(LogMyProject, Log, TEXT("UnitID=%d | OrderID=%d | Executing"),
			UnitID, CurrentOrder.OrderID);
		return true;

	case EPathFollowingRequestResult::AlreadyAtGoal:
		CurrentOrder.OrderState = EUnitOrderState::Completed;
		UE_LOG(LogMyProject, Log, TEXT("UnitID=%d | Already at goal"), UnitID);
		return true;

	default:
		CurrentOrder.OrderState = EUnitOrderState::Failed;
		UE_LOG(LogMyProject, Warning, TEXT("UnitID=%d | Move failed"), UnitID);
		return false;
	}
}

void AMyProjectCharacter::UnbindMoveFinished()
{
	if (UPathFollowingComponent* Path = ActivePathFollowing.Get())
	{
		Path->OnRequestFinished.Remove(MoveFinishedHandle);
	}

	MoveFinishedHandle.Reset();
	ActivePathFollowing.Reset();
	ActiveMoveID = FAIRequestID::InvalidRequest;
}

void AMyProjectCharacter::HandleMoveFinished(FAIRequestID RequestID, const FPathFollowingResult& Result)
{
	if (!ActiveMoveID.IsEquivalent(RequestID) || CurrentOrder.OrderState != EUnitOrderState::Executing)
	{
		return;
	}

	UnbindMoveFinished();

	CurrentOrder.OrderState = Result.IsSuccess() ? EUnitOrderState::Completed : EUnitOrderState::Failed;

	UE_LOG(LogMyProject, Log, TEXT("UnitID=%d | OrderID=%d | %s"),
		UnitID, CurrentOrder.OrderID,
		Result.IsSuccess() ? TEXT("Completed") : TEXT("Failed"));
}

void AMyProjectCharacter::CancelCurrentMoveOrder()
{
	// 이동 명령인지 검사
	if (CurrentOrder.OrderType != EUnitOrderType::Move)
	{
		return;
	}

	// 취소 가능한 명령 상태인지 검사
	if (CurrentOrder.OrderState != EUnitOrderState::Pending &&
		CurrentOrder.OrderState != EUnitOrderState::Executing &&
		CurrentOrder.OrderState != EUnitOrderState::Suspended)
	{
		return;
	}

	// 기존 이동 완료 이벤트 해제
	UnbindMoveFinished();

	// 명령 취소 처리
	CurrentOrder.OrderState = EUnitOrderState::Cancelled;

	// AI 이동 중단
	if (AAIController* AI = Cast<AAIController>(GetController()))
	{
		AI->StopMovement();
	}

	UE_LOG(LogMyProject, Log, TEXT("UnitID=%d | OrderID=%d | Cancelled"), UnitID, CurrentOrder.OrderID);
}