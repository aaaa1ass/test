#pragma once

#include "CoreMinimal.h"
#include "UnitOrderTypes.generated.h"


//  유닛에게 전달하는 명령 종류
UENUM(BlueprintType)
enum class EUnitOrderType : uint8
{
	None UMETA(DisplayName = "None"),
	Move UMETA(DisplayName = "Move")
};

// 명령의 현재 수행 상태
UENUM(BlueprintType)
enum class EUnitOrderState : uint8 
{
	None		UMETA(DisplayName = "None"),
	Pending		UMETA(DisplayName = "Pending"),
	Executing	UMETA(DisplayName = "Executing"),
	Suspended	UMETA(DisplayName = "Suspended"),
	Completed	UMETA(DisplayName = "Completed"),
	Failed		UMETA(DisplayName = "Failed"),
	Cancelled	UMETA(DisplayName = "Cancelled"),
};

// 유닛 명령 정보
USTRUCT(BlueprintType)
struct FUnitOrder
{
	GENERATED_BODY()
	
	// 명령 식별 번호
	UPROPERTY(BlueprintReadOnly, Category = "Order")
	int32 OrderID = 0;
	
	// 명령 종류
	UPROPERTY(BlueprintReadOnly, Category = "Order")
	EUnitOrderType OrderType = EUnitOrderType::None;
	
	// 현재 명령 수행 상태
	UPROPERTY(BlueprintReadOnly, Category = "Order")
	EUnitOrderState OrderState = EUnitOrderState::None;
	
	// 이동 목표 위치
	UPROPERTY(BlueprintReadOnly, Category = "Order")
	FVector TargetLocation = FVector::ZeroVector;
	
	// 목적지 도착 인정 반경
	UPROPERTY(BlueprintReadOnly, Category = "Order")
	float AcceptanceRadius = 100.f;
	
};


