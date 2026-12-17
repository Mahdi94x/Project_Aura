// Project by Mahdi94x based on Stephen Ulibarri's create a multiplayer RPG with Unreal Engine's Gameplay Ability System (GAS) Course.

#pragma once

#include "CoreMinimal.h"
#include "Aura_ProjectileSpellGA.h"
#include "Aura_FireBolt.generated.h"

UCLASS()
class PROJECT_AURA_API UAura_FireBolt : public UAura_ProjectileSpellGA
{
	GENERATED_BODY()
	
public:
	virtual FString GetDescription(int32 Level) override;
	virtual FString GetNextLevelDescription(int32 Level) override;
	
	UFUNCTION(BlueprintCallable)
	void SpawnMultipleProjectiles(const FVector& ProjectileTargetLocation , const FGameplayTag& SocketTag, AActor* HomingTarget, bool bOverridePitch = false, float PitchOverride = 0);
	
protected:
	
	UPROPERTY(EditDefaultsOnly, Category = "Aura|ProjectileSpell")
	int32 MaxNumProjectiles = 5;
	
	UPROPERTY(EditDefaultsOnly, Category="Aura|ProjectileSpell")
	float ProjectileSpread = 90.f;
	
	UPROPERTY(EditDefaultsOnly, Category="Aura|ProjectileSpell")
	float HomingAccelerationMin = 1600.f;
	
	UPROPERTY(EditDefaultsOnly, Category="Aura|ProjectileSpell")
	float HomingAccelerationMax = 3200.f;
	
	UPROPERTY(EditDefaultsOnly, Category="Aura|ProjectileSpell")
	bool bLaunchHomingProjectiles = true;
	
};
