#include "DHZombieCharacter.h"
#include "DHCharacter.h"
#include "AIController.h"
#include "Kismet/GameplayStatics.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "NavigationSystem.h"

ADHZombieCharacter::ADHZombieCharacter()
{
    PrimaryActorTick.bCanEverTick = true;
    AutoPossessAI = EAutoPossessAI::PlacedInWorldOrSpawned;
    AIControllerClass = AAIController::StaticClass();
    GetCharacterMovement()->MaxWalkSpeed = 210.0f;
}

void ADHZombieCharacter::BeginPlay()
{
    Super::BeginPlay();
    Health = MaxHealth;
}

void ADHZombieCharacter::Tick(float DeltaSeconds)
{
    Super::Tick(DeltaSeconds);
    if (bDead) return;
    AttackTimer -= DeltaSeconds;
    UpdateAI();
}

void ADHZombieCharacter::UpdateAI()
{
    ADHCharacter* Player = Cast<ADHCharacter>(UGameplayStatics::GetPlayerCharacter(this, 0));
    if (!Player || !GetController()) return;

    const float Distance = FVector::Dist(GetActorLocation(), Player->GetActorLocation());
    if (Distance <= DetectionRadius)
    {
        if (AAIController* AI = Cast<AAIController>(GetController()))
        {
            AI->MoveToActor(Player, AttackRange * 0.75f);
        }

        if (Distance <= AttackRange && AttackTimer <= 0.0f)
        {
            Player->ReceiveDamage(AttackDamage);
            AttackTimer = AttackCooldown;
        }
    }
}

void ADHZombieCharacter::ReceiveDamage(float Amount)
{
    if (bDead || Amount <= 0.0f) return;
    Health = FMath::Max(0.0f, Health - Amount);
    if (Health <= 0.0f)
    {
        bDead = true;
        GetCharacterMovement()->DisableMovement();
        SetLifeSpan(3.0f);
    }
}
