// Project by Mahdi94x based on Stephen Ulibarri's create a multiplayer RPG with Unreal Engine's Gameplay Ability System (GAS) Course.

#include "Passive_NiagaraComponent.h"
#include "AbilitySystem/Aura_AbilitySystemComponent.h"
#include "Interaction/CombatInterface.h"

UPassive_NiagaraComponent::UPassive_NiagaraComponent()
{

	PrimaryComponentTick.bCanEverTick = false;
	bAutoActivate = false;
	
	
}

void UPassive_NiagaraComponent::BeginPlay()
{
	Super::BeginPlay();
	
	if (UAura_AbilitySystemComponent* AuraAsc = 
		Cast<UAura_AbilitySystemComponent>(UAbilitySystemBlueprintLibrary::GetAbilitySystemComponent(GetOwner())))
	{
		AuraAsc->ActivatePassiveEffectDelegate.AddUObject(this, &UPassive_NiagaraComponent::OnPassiveActivate);
	}
	else if (const TScriptInterface<ICombatInterface> CombatInterface = GetOwner())
	{
		CombatInterface->GetOnAscRegisteredDelegate().AddLambda([this](UAbilitySystemComponent* Asc)
		{
			if (UAura_AbilitySystemComponent* AuraAsc = 
				Cast<UAura_AbilitySystemComponent>(UAbilitySystemBlueprintLibrary::GetAbilitySystemComponent(GetOwner())))
			{
				AuraAsc->ActivatePassiveEffectDelegate.AddUObject(this, &UPassive_NiagaraComponent::OnPassiveActivate);
			}
		});
	}
}

void UPassive_NiagaraComponent::OnPassiveActivate(const FGameplayTag& AssetTag, bool bActivate)
{
	if (AssetTag.MatchesTagExact(PassiveSpellTag))
	{
		if (bActivate && !IsActive())
		{
			Activate();
		}
		else
		{
			Deactivate();
		}
	}
}


