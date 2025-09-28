// BombardChar.cpp

#include "BombardChar.h"
#include "Engine/Engine.h"
#include "GameFramework/PlayerController.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Components/SkeletalMeshComponent.h"
#include "Camera/CameraComponent.h"
#include "EnhancedInputSubsystems.h"
#include "EnhancedInputComponent.h"

ABombardChar::ABombardChar()
{
    PrimaryActorTick.bCanEverTick = true;

    // Create FP mesh & camera
    FirstPersonMeshComponent = CreateDefaultSubobject<USkeletalMeshComponent>(TEXT("FirstPersonMesh"));
    check(FirstPersonMeshComponent);
    FirstPersonMeshComponent->SetupAttachment(GetMesh());

    FirstPersonCameraComponent = CreateDefaultSubobject<UCameraComponent>(TEXT("FirstPersonCamera"));
    check(FirstPersonCameraComponent);
    FirstPersonCameraComponent->SetupAttachment(FirstPersonMeshComponent, FName("head"));
    FirstPersonCameraComponent->SetRelativeLocationAndRotation(
        FirstPersonCameraOffset, FRotator(0.f, 0.f, 0.f));
    FirstPersonCameraComponent->bUsePawnControlRotation = true;

    // First-person render tweaks
    FirstPersonCameraComponent->bEnableFirstPersonFieldOfView = true;
    FirstPersonCameraComponent->bEnableFirstPersonScale = true;
    FirstPersonCameraComponent->FirstPersonFieldOfView = FirstPersonFieldOfView;
    FirstPersonCameraComponent->FirstPersonScale = FirstPersonScale;

    // World (third-person) mesh is what others see
    if (USkeletalMeshComponent* ThirdPerson = GetMesh())
    {
        ThirdPerson->FirstPersonPrimitiveType = EFirstPersonPrimitiveType::WorldSpaceRepresentation;
    }

    // FPS feel
    bUseControllerRotationYaw = true;
    GetCharacterMovement()->bOrientRotationToMovement = false;
}

void ABombardChar::BeginPlay()
{
    Super::BeginPlay();

    // Only owner sees FP mesh
    if (FirstPersonMeshComponent) { FirstPersonMeshComponent->SetOnlyOwnerSee(true); }

    // Add Mapping Context for this local player
    if (APlayerController* PC = Cast<APlayerController>(Controller))
    {
        if (ULocalPlayer* LP = PC->GetLocalPlayer())
        {
            if (UEnhancedInputLocalPlayerSubsystem* Sub =
                ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(LP))
            {
                if (FirstPersonContext) { Sub->AddMappingContext(FirstPersonContext, 0); }
            }
        }
    }

    // Optional: apply anim BP to FP mesh
    if (FirstPersonDefaultAnim && FirstPersonMeshComponent)
    {
        FirstPersonMeshComponent->SetAnimInstanceClass(FirstPersonDefaultAnim->GeneratedClass);
    }

    if (GEngine)
    {
        GEngine->AddOnScreenDebugMessage(-1, 5.f, FColor::Yellow,
            TEXT("BombardChar active (move + look + FP camera)"));
    }
}

void ABombardChar::Tick(float DeltaTime)
{
    Super::Tick(DeltaTime);
}

void ABombardChar::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
    if (UEnhancedInputComponent* EIC = CastChecked<UEnhancedInputComponent>(PlayerInputComponent))
    {
        if (MoveAction) EIC->BindAction(MoveAction, ETriggerEvent::Triggered, this, &ABombardChar::Move);

        if (JumpAction)
        {
            EIC->BindAction(JumpAction, ETriggerEvent::Started, this, &ACharacter::Jump);
            EIC->BindAction(JumpAction, ETriggerEvent::Completed, this, &ACharacter::StopJumping);
        }

        if (LookAction) EIC->BindAction(LookAction, ETriggerEvent::Triggered, this, &ABombardChar::Look);
    }
}

void ABombardChar::Move(const FInputActionValue& Value)
{
    const FVector2D V = Value.Get<FVector2D>();
    if (Controller)
    {
        AddMovementInput(GetActorRightVector(), V.X);
        AddMovementInput(GetActorForwardVector(), V.Y);
    }
}

void ABombardChar::Look(const FInputActionValue& Value)
{
    const FVector2D V = Value.Get<FVector2D>();
    if (Controller)
    {
        AddControllerYawInput(V.X);
        AddControllerPitchInput(V.Y);
    }
}