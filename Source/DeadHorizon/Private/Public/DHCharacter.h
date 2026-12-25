#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "DHCharacter.generated.h"

UCLASS()
class DEADHORIZON_API ADHCharacter : public ACharacter
{
    GENERATED_BODY()

public:
    ADHCharacter();

    virtual void SetupPlayerInputComponent(UInputComponent* PlayerInputComponent) override;
    virtual void Tick(float DeltaSeconds) override;

    UFUNCTION(BlueprintCallable, Category="Dead Horizon|Survival")
    void ReceiveDamage(float Amount);

    UFUNCTION(BlueprintCallable, Category="Dead Horizon|Survival")
    void RestoreHealth(float Amount);

    UFUNCTION(BlueprintCallable, Category="Dead Horizon|Combat")
    void MeleeAttack();

    UFUNCTION(BlueprintPure, Category="Dead Horizon|Survival")
    float GetHealth() const { return Health; }

    UFUNCTION(BlueprintPure, Category="Dead Horizon|Survival")
    float GetStamina() const { return Stamina; }

protected:
    virtual void BeginPlay() override;

private:
    void MoveForward(float Value);
    void MoveRight(float Value);
    void Turn(float Value);
    void LookUp(float Value);
    void SprintPressed();
    void SprintReleased();
    void CrouchPressed();
    void UpdateStamina(float DeltaSeconds);

    UPROPERTY(EditDefaultsOnly, Category="Survival", meta=(ClampMin="1.0"))
    float MaxHealth = 100.0f;

    UPROPERTY(VisibleAnywhere, Category="Survival")
    float Health = 100.0f;

    UPROPERTY(EditDefaultsOnly, Category="Survival")
    float MaxStamina = 100.0f;

    UPROPERTY(VisibleAnywhere, Category="Survival")
    float Stamina = 100.0f;

    UPROPERTY(EditDefaultsOnly, Category="Survival")
    float SprintStaminaDrain = 22.0f;

    UPROPERTY(EditDefaultsOnly, Category="Survival")
    float StaminaRecovery = 15.0f;

    UPROPERTY(EditDefaultsOnly, Category="Combat")
    float MeleeDamage = 35.0f;

    UPROPERTY(EditDefaultsOnly, Category="Combat")
    float MeleeRange = 150.0f;

    UPROPERTY(EditDefaultsOnly, Category="Combat")
    float MeleeRadius = 55.0f;

    bool bWantsToSprint = false;
    bool bIsDead = false;
};
