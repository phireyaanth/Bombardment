#include "BombardmentGameModeBase.h"
#include "Engine/Engine.h"

void ABombardmentGameModeBase::StartPlay() {
    Super::StartPlay();
    check(GEngine != nullptr);
    GEngine->AddOnScreenDebugMessage(-1, 5.0f, FColor::Yellow,
        TEXT("Hello World, this is BombardmentGameMode!"));
}
