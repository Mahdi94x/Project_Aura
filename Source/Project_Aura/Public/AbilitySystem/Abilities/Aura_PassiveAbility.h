// Project by Mahdi94x based on Stephen Ulibarri's create a multiplayer RPG with Unreal Engine's Gameplay Ability System (GAS) Course.

#pragma once

#include "CoreMinimal.h"
#include "Aura_BaseAbility.h"
#include "Aura_PassiveAbility.generated.h"

UCLASS()
class PROJECT_AURA_API UAura_PassiveAbility : public UAura_BaseAbility
{
	GENERATED_BODY()
	
public:
	
	void ReceiveDeactivate(const FGameplayTag& AbilityTag);
	
protected:
	virtual void ActivateAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo, const FGameplayEventData* TriggerEventData) override;
};
