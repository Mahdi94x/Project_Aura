#include "AbilitySystem/Debuff/Debuff_NiagaraComponent.h"
#include "AbilitySystemComponent.h"
#include "Interaction/CombatInterface.h"

UDebuff_NiagaraComponent::UDebuff_NiagaraComponent()
{
	PrimaryComponentTick.bCanEverTick = false;
	bAutoActivate = false;
}

void UDebuff_NiagaraComponent::BeginPlay()
{
	Super::BeginPlay();

	UAbilitySystemComponent* Asc = UAbilitySystemBlueprintLibrary::GetAbilitySystemComponent(GetOwner());
	const TScriptInterface<ICombatInterface> CombatInterface = GetOwner();
	
	if (Asc)
	{
		Asc->RegisterGameplayTagEvent(DebuffTag, EGameplayTagEventType::NewOrRemoved).
		AddUObject(this, &UDebuff_NiagaraComponent::DebuffTagChanged);
	}
	else if (CombatInterface)
	{
		CombatInterface->GetOnAscRegisteredDelegate().AddWeakLambda(this, [this](UAbilitySystemComponent* InAsc)
		{
			InAsc->RegisterGameplayTagEvent(DebuffTag, EGameplayTagEventType::NewOrRemoved).
			AddUObject(this, &UDebuff_NiagaraComponent::DebuffTagChanged);
		});
	}
	
	if (CombatInterface)
	{
		CombatInterface->GetOnCharacterDeathDelegate().AddDynamic(this, &UDebuff_NiagaraComponent::OnOwnerDeath);
	}
}

void UDebuff_NiagaraComponent::DebuffTagChanged(const FGameplayTag CallbackTag, int32 NewCount)
{
	const bool bValidOwner = IsValid(GetOwner());
	const bool bAliveOwner = GetOwner()->Implements<UCombatInterface>() && !ICombatInterface::Execute_IsDead(GetOwner());
		
	if (NewCount > 0 && bValidOwner && bAliveOwner) Activate();
	else Deactivate();
}

void UDebuff_NiagaraComponent::OnOwnerDeath(AActor* DeadActor)
{
	Deactivate();
}

