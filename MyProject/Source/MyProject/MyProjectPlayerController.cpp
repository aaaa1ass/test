// Copyright Epic Games, Inc. All Rights Reserved.
// Use of this file is governed by the Unreal Engine End User License Agreement in LICENSE.txt (https://www.unrealengine.com/eula), unless a custom license from Epic governs your use.


#include "MyProjectPlayerController.h"
#include "EnhancedInputSubsystems.h"
#include "Engine/LocalPlayer.h"
#include "InputMappingContext.h"
#include "Blueprint/UserWidget.h"
#include "MyProject.h"
#include "Widgets/Input/SVirtualJoystick.h"
#include "MyProjectCharacter.h"
#include "Commander/CommanderPawn.h"
#include "Components/InputComponent.h"
#include "Components/CapsuleComponent.h"
#include "DrawDebugHelpers.h"
#include "NavigationSystem.h"
#include "EnhancedInputComponent.h"
#include "InputAction.h"
#include "AIController.h"

void AMyProjectPlayerController::BeginPlay()
{
	Super::BeginPlay();
	UpdateControlInputMode();

	// only spawn touch controls on local player controllers
	if (IsLocalPlayerController() && ShouldUseTouchControls())
	{
		// spawn the mobile controls widget
		MobileControlsWidget = CreateWidget<UUserWidget>(this, MobileControlsWidgetClass);

		if (MobileControlsWidget)
		{
			// add the controls to the player screen
			MobileControlsWidget->AddToPlayerScreen(0);

		} else {

			UE_LOG(LogMyProject, Error, TEXT("Could not spawn mobile controls widget."));

		}

	}
}

void AMyProjectPlayerController::SetupInputComponent()
{
	Super::SetupInputComponent();
	
	
	// only add IMCs for local player controllers
	if (IsLocalPlayerController())
	{
		if (UEnhancedInputComponent* EnhancedInput = Cast<UEnhancedInputComponent>(InputComponent))
		{
			if (PossessUnitAction)
			{
				EnhancedInput->BindAction(PossessUnitAction, ETriggerEvent::Started,this, &AMyProjectPlayerController::HandlePossessUnit);
			}
			if (ReturnCommandAction)
			{
				EnhancedInput->BindAction(ReturnCommandAction,ETriggerEvent::Started,this, &AMyProjectPlayerController::HandleReturnCommand);
			}
			
			if (SelectUnitAction)
			{
				EnhancedInput->BindAction(SelectUnitAction,ETriggerEvent::Started,this,&AMyProjectPlayerController::HandleSelectUnit);
			}

			if (ClearSelectionAction)
			{
				EnhancedInput->BindAction(ClearSelectionAction,ETriggerEvent::Started,this,&AMyProjectPlayerController::HandleClearSelection);
			}
			
			if (MoveOrderAction)
			{
				EnhancedInput->BindAction(MoveOrderAction,ETriggerEvent::Started,this,&AMyProjectPlayerController::HandleMoveOrder);
			}
		}
	}
}

bool AMyProjectPlayerController::ShouldUseTouchControls() const
{
	// are we on a mobile platform? Should we force touch?
	return SVirtualJoystick::ShouldDisplayTouchInterface() || bForceTouchControls;
}

AMyProjectCharacter* AMyProjectPlayerController::FindUnitUnderCursor() const
{
	FHitResult Hit;
	if (!GetHitResultUnderCursorByChannel(UEngineTypes::ConvertToTraceType(ECC_Visibility), false, Hit))
	{
		return nullptr;
	}

	return Cast<AMyProjectCharacter>(Hit.GetActor());
}

void AMyProjectPlayerController::HandleSelectUnit()
{
	if (!Cast<ACommanderPawn>(GetPawn()))
	{
		return;
	}
	
	AMyProjectCharacter* Unit = FindUnitUnderCursor();

	if (!IsValid(Unit))
	{
		ClearUnitSelection();
		return;
	}

	if (!Unit->CanBeCommandedBy(CommanderPlayerID))
	{
		UE_LOG(LogTemp, Log, TEXT("Selection denied: UnitID=%d"),
			Unit->GetUnitID());
		return;
	}

	if (SelectedUnit.Get() == Unit)
	{
		return;
	}

	ClearUnitSelection();
	SelectedUnit = Unit;
	Unit->SetUnitSelected(true);

	UE_LOG(LogTemp, Log, TEXT("Selected: UnitID=%d"), Unit->GetUnitID());
}

void AMyProjectPlayerController::ClearUnitSelection()
{
	if (AMyProjectCharacter* Unit = SelectedUnit.Get())
	{
		Unit->SetUnitSelected(false);
		UE_LOG(LogTemp, Log, TEXT("Deselected: UnitID=%d"), Unit->GetUnitID());
	}

	SelectedUnit.Reset();
}

void AMyProjectPlayerController::SetPawn(APawn* InPawn)
{
	// 기존 빙의 대상 저장
	APawn* PreviousPawn = GetPawn();

	Super::SetPawn(InPawn);

	// 실제 빙의 대상이 변경된 경우에만 갱신
	if (HasActorBegunPlay() && PreviousPawn != GetPawn())
	{
		UpdateControlInputMode();
	}
}

void AMyProjectPlayerController::UpdateControlInputMode()
{
	if (!IsLocalPlayerController())
	{
		return;
	}

	// 현재 빙의 중인 Pawn을 기준으로 조작 모드 판단
	if (Cast<ACommanderPawn>(GetPawn()))
	{
		ApplyControlMode(EControlMode::Command);
	}
	else if (Cast<AMyProjectCharacter>(GetPawn()))
	{
		ApplyControlMode(EControlMode::DirectControl);
	}
}

void AMyProjectPlayerController::ApplyControlMode(EControlMode NewMode)
{
	if (!IsLocalPlayerController() || !GetLocalPlayer())
	{
		return;
	}
	
	// 이미 적용된 조작 모드인지 검사
	if (bControlModeInitialized && CurrentControlMode == NewMode)
	{
		return;
	}

	UEnhancedInputLocalPlayerSubsystem* Subsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(GetLocalPlayer());

	if (!Subsystem)
	{
		return;
	}

	// 입력 매핑 설정 확인
	if (!CommandContext || !DirectControlContext || (!ShouldUseTouchControls() && !MouseLookContext))
	{
		UE_LOG(LogTemp, Warning, TEXT("Control mapping context is missing"));
		return;
	}

	// 기존 조작 모드 매핑 제거
	Subsystem->RemoveMappingContext(CommandContext);
	Subsystem->RemoveMappingContext(DirectControlContext);

	if (MouseLookContext)
	{
		Subsystem->RemoveMappingContext(MouseLookContext);
	}

	CurrentControlMode = NewMode;
	bControlModeInitialized = true;
	
	switch (CurrentControlMode)
	{
	case EControlMode::Command:
		{
			// 지휘 모드 입력 활성화
			Subsystem->AddMappingContext(CommandContext, 0);

			bShowMouseCursor = true;

			FInputModeGameAndUI InputMode;
			InputMode.SetHideCursorDuringCapture(false);
			InputMode.SetLockMouseToViewportBehavior(
				EMouseLockMode::DoNotLock);

			SetInputMode(InputMode);

			UE_LOG(LogTemp, Log, TEXT("Control Mode: Command"));

			break;
		}

	case EControlMode::DirectControl:
		{
			// 직접 조작 모드 입력 활성화
			Subsystem->AddMappingContext(DirectControlContext, 0);

			if (!ShouldUseTouchControls() && MouseLookContext)
			{
				Subsystem->AddMappingContext(MouseLookContext, 0);
			}

			bShowMouseCursor = false;

			SetInputMode(FInputModeGameOnly());

			UE_LOG(LogTemp, Log, TEXT("Control Mode: DirectControl"));

			break;
		}
	}
}

void AMyProjectPlayerController::PlayerTick(float DeltaTime)
{
	Super::PlayerTick(DeltaTime);

	if (IsLocalPlayerController() && Cast<ACommanderPawn>(GetPawn()))
	{
		DrawSelectedUnitMarker();
	}
}

void AMyProjectPlayerController::DrawSelectedUnitMarker() const
{
	const AMyProjectCharacter* Unit = SelectedUnit.Get();
	if (!Unit)
	{
		return;
	}

	const UCapsuleComponent* Capsule = Unit->GetCapsuleComponent();
	const float HalfHeight = Capsule->GetScaledCapsuleHalfHeight();
	const float Radius = Capsule->GetScaledCapsuleRadius() + 20.f;
	const FVector Center = Capsule->GetComponentLocation() - FVector::UpVector * (HalfHeight - 5.f);

	DrawDebugCircle(GetWorld(), Center, Radius, 48, FColor::Green,false, 
		-1.f, 0, 4.f,FVector::ForwardVector, FVector::RightVector, false);
}

bool AMyProjectPlayerController::TryGetMoveDestination(
	FVector& OutDestination) const
{
	FHitResult Hit;
	if (!GetHitResultUnderCursorByChannel(
			UEngineTypes::ConvertToTraceType(ECC_Visibility), false, Hit))
	{
		return false;
	}

	// 유닛과 가파른 벽면은 이동 지점에서 제외
	if (Cast<APawn>(Hit.GetActor()) || Hit.ImpactNormal.Z < 0.7f)
	{
		return false;
	}

	UNavigationSystemV1* Nav = FNavigationSystem::GetCurrent<UNavigationSystemV1>(GetWorld());
	if (!Nav)
	{
		return false;
	}

	FNavLocation Projected;
	const FVector SearchExtent(50.f, 50.f, 100.f);
	if (!Nav->ProjectPointToNavigation(Hit.ImpactPoint, Projected, SearchExtent))
	{
		return false;
	}

	OutDestination = Projected.Location;
	return true;
}

void AMyProjectPlayerController::HandleMoveOrder()
{
	if (!Cast<ACommanderPawn>(GetPawn()))
	{
		return;
	}

	AMyProjectCharacter* Unit = SelectedUnit.Get();
	if (!Unit || !Unit->CanBeCommandedBy(CommanderPlayerID))
	{
		return;
	}

	FVector Destination;
	if (!TryGetMoveDestination(Destination))
	{
		UE_LOG(LogTemp, Warning, TEXT("Invalid move destination"));
		return;
	}
	
	if (!Unit->ReceiveMoveOrder(CommanderPlayerID, Destination))
	{
		UE_LOG(LogTemp, Warning, TEXT("Move order rejected"));
		return;
	}

	DrawDebugCircle(GetWorld(), Destination + FVector::UpVector * 5.f,45.f, 32, FColor::Blue, false, 
		2.f, 0, 4.f,FVector::ForwardVector, FVector::RightVector, false);
}

void AMyProjectPlayerController::HandlePossessUnit()
{
	ACommanderPawn* Commander = Cast<ACommanderPawn>(GetPawn());
	AMyProjectCharacter* Unit = SelectedUnit.Get();

	if (!HasAuthority() || !Commander || !Unit || !Unit->CanBeCommandedBy(CommanderPlayerID))
	{
		return;
	}
	
	// 빙의 전 기존 이동 명령 취소
	Unit->CancelCurrentMoveOrder();
	
	// 지휘 Pawn 저장
	SavedCommanderPawn = Commander;
	
	// 선택 유닛 빙의
	Possess(Unit);

	if (GetPawn() != Unit)
	{
		SavedCommanderPawn.Reset();
		UE_LOG(LogTemp, Warning, TEXT("Possess failed"));
		return;
	}

	ClearUnitSelection();
	UE_LOG(LogTemp, Log, TEXT("Possessed: UnitID=%d"), Unit->GetUnitID());
}

void AMyProjectPlayerController::HandleReturnCommand()
{
	// 현재 직접 조작 중인 유닛 저장
	AMyProjectCharacter* Unit = Cast<AMyProjectCharacter>(GetPawn());
	
	if (!HasAuthority() || !IsValid(Unit))
	{
		return;
	}

	ACommanderPawn* Commander = Cast<ACommanderPawn>(SavedCommanderPawn.Get());

	if (!IsValid(Commander))
	{
		UE_LOG(LogTemp, Warning, TEXT("Commander pawn unavailable"));
		return;
	}

	// 지휘 모드 복귀
	Possess(Commander);

	if (GetPawn() != Commander)
	{
		UE_LOG(LogTemp, Warning, TEXT("Return command failed"));
		return;
	}

	SavedCommanderPawn.Reset();
	
	if (!IsValid(Unit))
	{
		return;
	}
	
	// AIController가 존재하지 않으면 생성
	if (!Unit->GetController())
	{
		Unit->SpawnDefaultController();
	}
	
	// AIController 복구 여부 확인
	if (!Cast<AAIController>(Unit->GetController()))
	{
		UE_LOG(LogTemp, Warning, TEXT("AI restore failed: UnitID=%d"), Unit->GetUnitID());
		return;
	}
	
	UE_LOG(LogTemp, Log, TEXT("Returned to Command Mode | AI restored: UnitID=%d"), Unit->GetUnitID());
}

void AMyProjectPlayerController::HandleClearSelection()
{
	if (!Cast<ACommanderPawn>(GetPawn()))
	{
		return;
	}

	ClearUnitSelection();
}

