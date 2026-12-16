#pragma once

#include "CoreMinimal.h"
#include "ControlMode.generated.h"

UENUM(BlueprintType)
enum class EControlMode : uint8
{
	Command UMETA(DisplayName = "Command"),
	DirectControl UMETA(DisplayName = "Direct Control")
};