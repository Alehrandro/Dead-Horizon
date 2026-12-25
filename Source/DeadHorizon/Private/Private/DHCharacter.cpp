#include "DHCharacter.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Components/CapsuleComponent.h"
#include "DrawDebugHelpers.h"
#include "Engine/World.h"
#include "DHZombieCharacter.h"

ADHCharacter::ADHCharacter()
{
    PrimaryActorTick.bCanEverTick = true;
    GetCharacterMovement()->MaxWalkSpeed = 340.0f;
    GetCharacterMovement()->MaxWalkSpeedCrouched = 150.0f;
    GetCharacterMovement()->bOrientRotationToMovement = true;
    bUseControllerRotationYaw = false;
    Health = MaxHealth;
    Stamina = MaxStamina;
}

void ADHCharacter::BeginPlay()
{
    Super::BeginPlay();
    Health = MaxHealth;
    Stamina = MaxStamina;
}

void ADHCharacter::Tick(float DeltaSeconds)
{
    Super::Tick(DeltaSeconds);
    UpdateStamina(DeltaSeconds);
}

void ADHCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
    Super::SetupPlayerInputComponent(PlayerInputComponent);

    PlayerInputComponent->BindAxis("MoveForward", this, &ADHCharacter::MoveForward);
    PlayerInputComponent->BindAxis("MoveRight", this, &ADHCharacter::MoveRight);
    PlayerInputComponent->BindAxis("Turn", this, &ADHCharacter::Turn);
    PlayerInputComponent->BindAxis("LookUp", this, &ADHCharacter::LookUp);

    PlayerInputComponent->BindAction("Jump", IE_Pressed, this, &ACharacter::Jump);
    PlayerInputComponent->BindAction("Jump", IE_Released, this, &ACharacter::StopJumping);
    PlayerInputComponent->BindAction("Sprint", IE_Pressed, this, &ADHCharacter::SprintPressed);
    PlayerInputComponent->BindAction("Sprint", IE_Released, this, &ADHCharacter::SprintReleased);
    PlayerInputComponent->BindAction("Crouch", IE_Pressed, this, &ADHCharacter::CrouchPressed);
    PlayerInputComponent->BindAction("Attack", IE_Pressed, this, &ADHCharacter::MeleeAttack);
}

void ADHCharacter::MoveForward(float Value)
{
    if (!Controller || FMath::IsNearlyZero(Value)) return;
    const FRotator YawRotation(0.f, Controller->GetControlRotation().Yaw, 0.f);
    AddMovementInput(FRotationMatrix(YawRotation).GetUnitAxis(EAxis::X), Value);
}

void ADHCharacter::MoveRight(float Value)
{
    if (!Controller || FMath::IsNearlyZero(Value)) return;
    const FRotator YawRotation(0.f, Controller->GetControlRotation().Yaw, 0.f);
    AddMovementInput(FRotationMatrix(YawRotation).GetUnitAxis(EAxis::Y), Value);
}

void ADHCharacter::Turn(float Value) { AddControllerYawInput(Value); }
void ADHCharacter::LookUp(float Value) { AddControllerPitchInput(Value); }

void ADHCharacter::SprintPressed()
{
    if (Stamina > 1.0f && !bIsDead)
    {
        bWantsToSprint = true;
        GetCharacterMovement()->MaxWalkSpeed = 560.0f;
    }
}

void ADHCharacter::SprintReleased()
{
    bWantsToSprint = false;
    GetCharacterMovement()->MaxWalkSpeed = 340.0f;
}

void ADHCharacter::CrouchPressed()
{
    if (bIsCrouched) UnCrouch();
    else Crouch();
}

void ADHCharacter::UpdateStamina(float DeltaSeconds)
{
    if (bWantsToSprint && GetVelocity().SizeSquared() > 100.0f && Stamina > 0.0f)
    {
        Stamina = FMath::Max(0.0f, Stamina - SprintStaminaDrain * DeltaSeconds);
        if (Stamina <= 0.0f) SprintReleased();
    }
    else
    {
        Stamina = FMath::Min(MaxStamina, Stamina + StaminaRecovery * DeltaSeconds);
    }
}

void ADHCharacter::ReceiveDamage(float Amount)
{
    if (bIsDead || Amount <= 0.0f) return;
    Health = FMath::Max(0.0f, Health - Amount);
    if (Health <= 0.0f)
    {
        bIsDead = true;
        GetCharacterMovement()->DisableMovement();
        SprintReleased();
    }
}

void ADHCharacter::RestoreHealth(float Amount)
{
    if (Amount > 0.0f && !bIsDead)
        Health = FMath::Min(MaxHealth, Health + Amount);
}

void ADHCharacter::MeleeAttack()
{
    if (bIsDead || !GetWorld()) return;

    const FVector Start = GetActorLocation() + FVector(0, 0, 45);
    const FVector End = Start + GetActorForwardVector() * MeleeRange;

    FCollisionQueryParams Params(SCENE_QUERY_STAT(DHMelee), false, this);
    TArray<FHitResult> Hits;
    const bool bHit = GetWorld()->SweepMultiByChannel(
        Hits, Start, End, FQuat::Identity,
        ECC_Pawn, FCollisionShape::MakeSphere(MeleeRadius), Params);

    if (bHit)
    {
        TSet<AActor*> DamagedActors;
        for (const FHitResult& Hit : Hits)
        {
            ADHZombieCharacter* Zombie = Cast<ADHZombieCharacter>(Hit.GetActor());
            if (Zombie && !DamagedActors.Contains(Zombie))
            {
                DamagedActors.Add(Zombie);
                Zombie->ReceiveDamage(MeleeDamage);
            }
        }
    }

#if !(UE_BUILD_SHIPPING)
    DrawDebugCapsule(GetWorld(), (Start + End) * 0.5f, MeleeRange * 0.5f,
        MeleeRadius, FRotationMatrix::MakeFromZ(GetActorForwardVector()).ToQuat(),
        FColor::Red, false, 0.35f, 0, 1.5f);
#endif
}
