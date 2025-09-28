// BombardChar.h
#pragma once

#include "CoreMinimal.h"
#include "Camera/CameraComponent.h"
#include "GameFramework/Character.h"
#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "InputActionValue.h"
#include "BombardChar.generated.h"



class AEquippableToolBase;
class UAnimBlueprint;
class UEquippableToolDefinition;
class UInputMappingContext;
class UInputAction;
class UInputComponent;
class UItemDefinition;
class UInventoryComponent;

UCLASS()
class BOMBARDMENT_API ABombardChar : public ACharacter
{
    GENERATED_BODY()

public:
    ABombardChar();

    virtual void BeginPlay() override;
    virtual void Tick(float DeltaTime) override;
    virtual void SetupPlayerInputComponent(UInputComponent* PlayerInputComponent) override;

    // Handlers
    UFUNCTION() void Move(const FInputActionValue& Value);
    UFUNCTION() void Look(const FInputActionValue& Value);

protected:
    // ---- Enhanced Input assets (set these in your Character BP) ----
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Input")
    TObjectPtr<UInputMappingContext> FirstPersonContext;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Input")
    TObjectPtr<UInputAction> MoveAction;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Input")
    TObjectPtr<UInputAction> JumpAction;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Input")
    TObjectPtr<UInputAction> LookAction;

    // ---- First-person components ----
    UPROPERTY(VisibleAnywhere, Category = "Camera")
    TObjectPtr<UCameraComponent> FirstPersonCameraComponent;

    UPROPERTY(VisibleAnywhere, Category = "Mesh")
    TObjectPtr<USkeletalMeshComponent> FirstPersonMeshComponent;

    // ---- Camera tuning ----
    UPROPERTY(EditAnywhere, Category = "Camera")
    FVector FirstPersonCameraOffset = FVector(2.8f, 5.9f, 0.0f);

    UPROPERTY(EditAnywhere, Category = "Camera")
    float FirstPersonFieldOfView = 70.0f;

    UPROPERTY(EditAnywhere, Category = "Camera")
    float FirstPersonScale = 0.6f;

    // Optional: assign ABP_Unarmed in BP
    UPROPERTY(EditAnywhere, Category = "Animation")
    TObjectPtr<UAnimBlueprint> FirstPersonDefaultAnim;
};