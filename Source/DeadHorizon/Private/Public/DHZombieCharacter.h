#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "DHZombieCharacter.generated.h"

UCLASS()
class DEADHORIZON_API ADHZombieCharacter : public ACharacter
{
    GENERATED_BODY()

public:
    ADHZombieCharacter();
    virtual void Tick(float DeltaSeconds) override;

    UFUNCTION(BlueprintCallable, Category="Zombie")
    void ReceiveDamage(float Amount);

protected:
    virtual void BeginPlay() override;

private:
    void UpdateAI();

    UPROPERTY(EditDefaultsOnly, Category="Zombie")
    float MaxHealth = 100.0f;

    UPROPERTY(VisibleAnywhere, Category="Zombie")
    float Health = 100.0f;

    UPROPERTY(EditDefaultsOnly, Category="Zombie")
    float DetectionRadius = 1400.0f;

    UPROPERTY(EditDefaultsOnly, Category="Zombie")
    float AttackRange = 150.0f;

    UPROPERTY(EditDefaultsOnly, Category="Zombie")
    float AttackDamage = 12.0f;

    UPROPERTY(EditDefaultsOnly, Category="Zombie")
    float AttackCooldown = 1.6f;

    float AttackTimer = 0.0f;
    bool bDead = false;
};
