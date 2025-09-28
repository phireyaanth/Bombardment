#pragma once
#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "BombardmentGameModeBase.generated.h"

UCLASS()
class BOMBARDMENT_API ABombardmentGameModeBase : public AGameModeBase {
    GENERATED_BODY()
public:
    virtual void StartPlay() override;
};
