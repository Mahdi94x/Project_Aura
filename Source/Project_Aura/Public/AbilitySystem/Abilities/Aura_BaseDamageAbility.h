// Project by Mahdi94x based on Stephen Ulibarri's create a multiplayer RPG with Unreal Engine's Gameplay Ability System (GAS) Course.

#pragma once

#include "CoreMinimal.h"
#include "Aura_AbilityTypes.h"
#include "Aura_BaseAbility.h"
#include "Interaction/CombatInterface.h"
#include "Aura_BaseDamageAbility.generated.h"

UCLASS()
class PROJECT_AURA_API UAura_BaseDamageAbility : public UAura_BaseAbility
{
	GENERATED_BODY()
	
public:
	
	//UFUNCTION(BlueprintCallable)
	//void CauseDamage_Melee(AActor* TargetActor);
	
	UFUNCTION(blueprintPure)
	float GetDamageAtLevel() const;
	
	UFUNCTION(BlueprintPure)
	FDamageEffectParams MakeDamageEffectParamsFromAbilityDefaults(AActor* TargetActor = nullptr) const;
	
protected:
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Aura|Damage")
	TSubclassOf<UGameplayEffect> DamageEffectClass;
	
	UPROPERTY(EditDefaultsOnly, Category = "Aura|Damage")
	FGameplayTag DamageType;
	
	UPROPERTY(EditDefaultsOnly, Category = "Aura|Damage")
	FScalableFloat Damage;
	
	UPROPERTY(EditDefaultsOnly, Category = "Aura|Damage")
	float DeathImpulseMagnitude = 1000.f;
	
	UPROPERTY(EditDefaultsOnly, Category = "Aura|Damage")
	float KnockbackForceMagnitude = 500.f;
	
	UPROPERTY(EditDefaultsOnly, Category = "Aura|Damage")
	float KnockbackChance = 0.f;
	
	UPROPERTY(EditDefaultsOnly, Category = "Aura|Damage")
	float DebuffChance = 20.f;
	
	UPROPERTY(EditDefaultsOnly, Category = "Aura|Damage")
	float DebuffDamage = 5.f;
	
	UPROPERTY(EditDefaultsOnly, Category = "Aura|Damage")
	float DebuffFrequency = 1.f;
	
	UPROPERTY(EditDefaultsOnly, Category = "Aura|Damage")
	float DebuffDuration = 5.f;
	
	UFUNCTION(BlueprintPure)
	FTaggedMontage GetRandomTaggedMontageFromArray(const TArray<FTaggedMontage>& TaggedMontagesArray) const;

};
