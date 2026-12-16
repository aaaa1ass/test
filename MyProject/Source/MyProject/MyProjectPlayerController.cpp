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
#include "InputCoreTypes.h"
#include "Components/CapsuleComponent.h"
#include "DrawDebugHelpers.h"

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
		InputComponent->BindKey(EKeys::LeftMouseButton, IE_Pressed,this, &AMyProjectPlayerController::HandleSelectUnit);
		
		// Add Input Mapping Contexts
		if (UEnhancedInputLocalPlayerSubsystem* Subsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(GetLocalPlayer()))
		{
			for (UInputMappingContext* CurrentContext : DefaultMappingContexts)
			{
				Subsystem->AddMappingContext(CurrentContext, 0);
			}

			// only add these IMCs if we're not using mobile touch input
			if (!ShouldUseTouchControls())
			{
				for (UInputMappingContext* CurrentContext : MobileExcludedMappingContexts)
				{
					Subsystem->AddMappingContext(CurrentContext, 0);
				}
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
	Super::SetPawn(InPawn);

	if (HasActorBegunPlay())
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

	const bool bCommandMode = Cast<ACommanderPawn>(GetPawn()) != nullptr;
	bShowMouseCursor = bCommandMode;
	
	if (bCommandMode)
	{
		FInputModeGameAndUI InputMode;
		InputMode.SetHideCursorDuringCapture(false);
		InputMode.SetLockMouseToViewportBehavior(EMouseLockMode::DoNotLock);
		SetInputMode(InputMode);
	}
	else
	{
		SetInputMode(FInputModeGameOnly());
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

