// Copyright Epic Games, Inc. All Rights Reserved.
// Use of this file is governed by the Unreal Engine End User License Agreement in LICENSE.txt (https://www.unrealengine.com/eula), unless a custom license from Epic governs your use.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "Logging/LogMacros.h"
#include "Types/UnitOrderTypes.h"
#include "AITypes.h"
#include "MyProjectCharacter.generated.h"

class USpringArmComponent;
class UCameraComponent;
class UInputAction;
class UPathFollowingComponent;
struct FPathFollowingResult;
struct FInputActionValue;

DECLARE_LOG_CATEGORY_EXTERN(LogTemplateCharacter, Log, All);

/**
 *  A simple player-controllable third person character
 *  Implements a controllable orbiting camera
 */
UCLASS(abstract)
class AMyProjectCharacter : public ACharacter
{
	GENERATED_BODY()

	/** Camera boom positioning the camera behind the character */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Components", meta = (AllowPrivateAccess = "true"))
	USpringArmComponent* CameraBoom;

	/** Follow camera */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Components", meta = (AllowPrivateAccess = "true"))
	UCameraComponent* FollowCamera;
	
protected:
	
	// 유닛 고유 식별 번호
	UPROPERTY(EditInstanceOnly, BlueprintReadOnly, Category = "Unit|Identity")
	int32 UnitID = INDEX_NONE;
	
	// 유닛 소속 팀
	UPROPERTY(EditInstanceOnly, BlueprintReadOnly, Category = "Unit|Identity")
	int32 TeamID = INDEX_NONE;
	
	// 해당 유닛의 명령 권한을 가진 플레이어
	UPROPERTY(EditInstanceOnly, BlueprintReadOnly, Category = "Unit|Identity")
	int32 CommandingPlayerID = INDEX_NONE;
	
	// 현재 유닛 선택 여부
	UPROPERTY(Transient, BlueprintReadOnly, Category = "Unit|Selection")
	bool bIsSelected = false;
	
	UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly, Transient, Category = "Unit|Command")
	FUnitOrder CurrentOrder;
	
	/** Jump Input Action */
	UPROPERTY(EditAnywhere, Category="Input")
	UInputAction* JumpAction;

	/** Move Input Action */
	UPROPERTY(EditAnywhere, Category="Input")
	UInputAction* MoveAction;

	/** Look Input Action */
	UPROPERTY(EditAnywhere, Category="Input")
	UInputAction* LookAction;

	/** Mouse Look Input Action */
	UPROPERTY(EditAnywhere, Category="Input")
	UInputAction* MouseLookAction;

public:

	/** Constructor */
	AMyProjectCharacter();
	
	bool ExecuteMoveOrder();
	TWeakObjectPtr<UPathFollowingComponent> ActivePathFollowing;
	FDelegateHandle MoveFinishedHandle;
	FAIRequestID ActiveMoveID;

	void UnbindMoveFinished();
	void HandleMoveFinished(FAIRequestID RequestID, const FPathFollowingResult& Result);
	bool ReceiveMoveOrder(int32 PlayerID, const FVector& Destination);
	void CancelCurrentMoveOrder();
	const FUnitOrder& GetCurrentOrder() const { return CurrentOrder; }

protected:

	/** Initialize input action bindings */
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;

protected:

	/** Called for movement input */
	void Move(const FInputActionValue& Value);

	/** Called for looking input */
	void Look(const FInputActionValue& Value);

public:

	/** Handles move inputs from either controls or UI interfaces */
	UFUNCTION(BlueprintCallable, Category="Input")
	virtual void DoMove(float Right, float Forward);

	/** Handles look inputs from either controls or UI interfaces */
	UFUNCTION(BlueprintCallable, Category="Input")
	virtual void DoLook(float Yaw, float Pitch);

	/** Handles jump pressed inputs from either controls or UI interfaces */
	UFUNCTION(BlueprintCallable, Category="Input")
	virtual void DoJumpStart();

	/** Handles jump pressed inputs from either controls or UI interfaces */
	UFUNCTION(BlueprintCallable, Category="Input")
	virtual void DoJumpEnd();

public:
	bool InitializeUnit(int32 InUnitID, int32 InTeamID, int32 InCommandingPlayerID);
	
	// 유닛 고유 번호 반환
	UFUNCTION(BlueprintPure, Category = "Unit|Identity")
	int32 GetUnitID() const { return UnitID; }
	
	// 소속 팀 반환
	UFUNCTION(BlueprintPure, Category = "Unit|Identity")
	int32 GetTeamID() const { return TeamID; }
	
	// 담당 플레이어 번호 반환
	UFUNCTION(BlueprintPure, Category = "Unit|Identity")
	int32 GetCommandingPlayerID() const { return CommandingPlayerID; }
	
	// 유닛 선택 여부 반환
	UFUNCTION(BlueprintPure, Category = "Unit|Selection")
	bool IsUnitSelected() const { return bIsSelected; }
	
	void SetUnitSelected(bool bSelected) { bIsSelected = bSelected; }
	
	// 유닛 식별 정보 유효성 검사
	UFUNCTION(BlueprintPure, Category = "Unit|Identity")
	bool HasValidUnitIdentity() const;
	
	// 동일한 팀인지 검사
	UFUNCTION(BlueprintPure, Category = "Unit|Identity")
	bool IsSameTeam(const AMyProjectCharacter* OtherUnit) const;
	
	// 해당 플레이어의 명령 권한 검사
	UFUNCTION(BlueprintPure, Category = "Unit|Command")
	bool CanBeCommandedBy(int32 PlayerID) const;

	/** Returns CameraBoom subobject **/
	FORCEINLINE class USpringArmComponent* GetCameraBoom() const { return CameraBoom; }

	/** Returns FollowCamera subobject **/
	FORCEINLINE class UCameraComponent* GetFollowCamera() const { return FollowCamera; }
};

