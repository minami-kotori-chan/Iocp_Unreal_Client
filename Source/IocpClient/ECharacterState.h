#pragma once

#include "CoreMinimal.h"
#include "ECharacterState.generated.h"

UENUM(BlueprintType)
enum class ECharacterState : uint8
{
    Idle    UMETA(DisplayName = "Idle"),
    Walking UMETA(DisplayName = "Walking"),
    Jumping UMETA(DisplayName = "Jumping")
};
