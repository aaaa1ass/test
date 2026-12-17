// Copyright Epic Games, Inc. All Rights Reserved.
// Use of this file is governed by the Unreal Engine End User License Agreement in LICENSE.txt (https://www.unrealengine.com/eula), unless a custom license from Epic governs your use.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "Types/ControlMode.h"
#include "MyProjectPlayerController.generated.h"

class UInputMappingContext;
class UUserWidget;
class AMyProjectCharacter;
class UInputAction;

/**
 *  Basic PlayerController class for a third person game
 *  Manages input mappings
 */
UCLASS(abstract)
class AMyProjectPlayerController : public APlayerController
{
	GENERATED_BODY()
	
protected:
	// 지휘 모드 입력 매핑
	UPROPERTY(EditDefaultsOnly, Category = "Command|Mapping")
	TObjectPtr<UInputMappingContext> CommandContext;

	// 직접 조작 모드 입력 매핑
	UPROPERTY(EditDefaultsOnly, Category = "Command|Mapping")
	TObjectPtr<UInputMappingContext> DirectControlContext;

	// 직접 조작 모드 마우스 시점 입력 매핑
	UPROPERTY(EditDefaultsOnly, Category = "Command|Mapping")
	TObjectPtr<UInputMappingContext> MouseLookContext;
	
	// 현재 플레이어 조작 모드
	UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly, Transient, Category = "Command|Control")
	EControlMode CurrentControlMode = EControlMode::Command;
	
	// 최초 입력 모드 적용 여부
	bool bControlModeInitialized = false;
	
	/** Mobile controls widget to spawn */
	UPROPERTY(EditAnywhere, Category="Input|Touch Controls")
	TSubclassOf<UUserWidget> MobileControlsWidgetClass;

	/** Pointer to the mobile controls widget */
	UPROPERTY()
	TObjectPtr<UUserWidget> MobileControlsWidget;

	/** If true, the player will use UMG touch controls even if not playing on mobile platforms */
	UPROPERTY(EditAnywhere, Config, Category = "Input|Touch Controls")
	bool bForceTouchControls = false;
	
	virtual void SetPawn(APawn* InPawn) override;
	void UpdateControlInputMode();
	
	// 조작 모드에 따른 입력 매핑 적용
	void ApplyControlMode(EControlMode NewMode);

	/** Gameplay initialization */
	virtual void BeginPlay() override;

	/** Input mapping context setup */
	virtual void SetupInputComponent() override;
	
	virtual void PlayerTick(float DeltaTime) override;
	void DrawSelectedUnitMarker() const;

	/** Returns true if the player should use UMG touch controls */
	bool ShouldUseTouchControls() const;
	
	AMyProjectCharacter* FindUnitUnderCursor() const;
	void HandleSelectUnit();
	void HandleClearSelection();

	// 싱글플레이 테스트용 지휘자 ID
	UPROPERTY(EditDefaultsOnly, Category = "Command")
	int32 CommanderPlayerID = 1;
	
	UPROPERTY(EditDefaultsOnly, Category = "Command|Input")
	TObjectPtr<UInputAction> PossessUnitAction;

	UPROPERTY(EditDefaultsOnly, Category = "Command|Input")
	TObjectPtr<UInputAction> ReturnCommandAction;

	UPROPERTY(Transient)
	TWeakObjectPtr<APawn> SavedCommanderPawn;
	
	// 유닛 선택 입력
	UPROPERTY(EditDefaultsOnly, Category = "Command|Input")
	TObjectPtr<UInputAction> SelectUnitAction;

	// 유닛 선택 해제 입력
	UPROPERTY(EditDefaultsOnly, Category = "Command|Input")
	TObjectPtr<UInputAction> ClearSelectionAction;

	// 이동 명령 입력
	UPROPERTY(EditDefaultsOnly, Category = "Command|Input")
	TObjectPtr<UInputAction> MoveOrderAction;

	void HandlePossessUnit();
	void HandleReturnCommand();

	// 현재 선택한 유닛
	UPROPERTY(Transient)
	TWeakObjectPtr<AMyProjectCharacter> SelectedUnit;

	void ClearUnitSelection();

	void HandleMoveOrder();
	bool TryGetMoveDestination(FVector& OutDestination) const;
};
