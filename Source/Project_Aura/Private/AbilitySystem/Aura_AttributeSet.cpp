// Project by Mahdi94x based on Stephen Ulibarri's create a multiplayer RPG with Unreal Engine's Gameplay Ability System (GAS) Course.

#include "AbilitySystem/Aura_AttributeSet.h"
#include "AbilitySystemBlueprintLibrary.h"
#include "Aura_AbilityTypes.h"
#include "GameplayEffectExtension.h"
#include "Net/UnrealNetwork.h"
#include "GameFramework/Character.h"
#include "GameplayTagContainer.h"
#include "Aura_GameplayTags.h"
#include "AbilitySystem/Aura_AbilitySystemLibrary.h"
#include "GameplayEffectComponents/TargetTagsGameplayEffectComponent.h"
#include "Interaction/CombatInterface.h"
#include "Interaction/PlayerInterface.h"
#include "PlayerController/Aura_PlayerController.h"

UAura_AttributeSet::UAura_AttributeSet()
{
	const FAura_GameplayTags& GameplayTags = FAura_GameplayTags::Get();

	/* Primary Attributes*/
	TagsToAttributesMap.Add(GameplayTags.Attributes_Primary_Strength, GetStrengthAttribute);
	TagsToAttributesMap.Add(GameplayTags.Attributes_Primary_Intelligence, GetIntelligenceAttribute);
	TagsToAttributesMap.Add(GameplayTags.Attributes_Primary_Resilience, GetResilienceAttribute);
	TagsToAttributesMap.Add(GameplayTags.Attributes_Primary_Vigor, GetVigorAttribute);

	/* Secondary Attributes*/
	TagsToAttributesMap.Add(GameplayTags.Attributes_Secondary_Armor, GetArmorAttribute);
	TagsToAttributesMap.Add(GameplayTags.Attributes_Secondary_ArmorPenetration, GetArmorPenetrationAttribute);
	TagsToAttributesMap.Add(GameplayTags.Attributes_Secondary_BlockChance, GetBlockChanceAttribute);
	TagsToAttributesMap.Add(GameplayTags.Attributes_Secondary_CriticalHitChance, GetCriticalHitChanceAttribute);
	TagsToAttributesMap.Add(GameplayTags.Attributes_Secondary_CriticalHitDamage, GetCriticalHitDamageAttribute);
	TagsToAttributesMap.Add(GameplayTags.Attributes_Secondary_CriticalHitResistance, GetCriticalHitResistanceAttribute);
	TagsToAttributesMap.Add(GameplayTags.Attributes_Secondary_HealthRegeneration, GetHealthRegenerationAttribute);
	TagsToAttributesMap.Add(GameplayTags.Attributes_Secondary_ManaRegeneration, GetManaRegenerationAttribute);
	TagsToAttributesMap.Add(GameplayTags.Attributes_Secondary_MaxHealth, GetMaxHealthAttribute);
	TagsToAttributesMap.Add(GameplayTags.Attributes_Secondary_MaxMana, GetMaxManaAttribute);
	
	/*Secondary (Resistance Attributes)*/
	TagsToAttributesMap.Add(GameplayTags.Attributes_Secondary_FireResistance, GetFireResistanceAttribute);
	TagsToAttributesMap.Add(GameplayTags.Attributes_Secondary_ArcaneResistance, GetArcaneResistanceAttribute);
	TagsToAttributesMap.Add(GameplayTags.Attributes_Secondary_LightningResistance, GetLightningResistanceAttribute);
	TagsToAttributesMap.Add(GameplayTags.Attributes_Secondary_PhysicalResistance, GetPhysicalResistanceAttribute);
	
}

void UAura_AttributeSet::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);
	
    // Primary Attributes
	DOREPLIFETIME_CONDITION_NOTIFY(UAura_AttributeSet, Strength, COND_None, REPNOTIFY_Always);	
	DOREPLIFETIME_CONDITION_NOTIFY(UAura_AttributeSet, Intelligence, COND_None, REPNOTIFY_Always);
	DOREPLIFETIME_CONDITION_NOTIFY(UAura_AttributeSet, Resilience, COND_None, REPNOTIFY_Always);
	DOREPLIFETIME_CONDITION_NOTIFY(UAura_AttributeSet, Vigor, COND_None, REPNOTIFY_Always);
	
	// Vital Attributes
	DOREPLIFETIME_CONDITION_NOTIFY(UAura_AttributeSet, Health, COND_None, REPNOTIFY_Always);
	DOREPLIFETIME_CONDITION_NOTIFY(UAura_AttributeSet, Mana, COND_None, REPNOTIFY_Always);

	// Secondary Attributes
	DOREPLIFETIME_CONDITION_NOTIFY(UAura_AttributeSet, MaxHealth, COND_None, REPNOTIFY_Always);
	DOREPLIFETIME_CONDITION_NOTIFY(UAura_AttributeSet, MaxMana, COND_None, REPNOTIFY_Always);
	DOREPLIFETIME_CONDITION_NOTIFY(UAura_AttributeSet, Armor, COND_None, REPNOTIFY_Always);
	DOREPLIFETIME_CONDITION_NOTIFY(UAura_AttributeSet, ArmorPenetration, COND_None, REPNOTIFY_Always);
	DOREPLIFETIME_CONDITION_NOTIFY(UAura_AttributeSet, BlockChance, COND_None, REPNOTIFY_Always);
	DOREPLIFETIME_CONDITION_NOTIFY(UAura_AttributeSet, CriticalHitChance, COND_None, REPNOTIFY_Always);
	DOREPLIFETIME_CONDITION_NOTIFY(UAura_AttributeSet, CriticalHitDamage, COND_None, REPNOTIFY_Always);
	DOREPLIFETIME_CONDITION_NOTIFY(UAura_AttributeSet, CriticalHitResistance, COND_None, REPNOTIFY_Always);
	DOREPLIFETIME_CONDITION_NOTIFY(UAura_AttributeSet, HealthRegeneration, COND_None, REPNOTIFY_Always);
	DOREPLIFETIME_CONDITION_NOTIFY(UAura_AttributeSet, ManaRegeneration, COND_None, REPNOTIFY_Always);
	
	// Secondary (Resistance Attributes)
	DOREPLIFETIME_CONDITION_NOTIFY(UAura_AttributeSet, FireResistance, COND_None, REPNOTIFY_Always);
	DOREPLIFETIME_CONDITION_NOTIFY(UAura_AttributeSet, ArcaneResistance, COND_None, REPNOTIFY_Always);
	DOREPLIFETIME_CONDITION_NOTIFY(UAura_AttributeSet, LightningResistance, COND_None, REPNOTIFY_Always);
	DOREPLIFETIME_CONDITION_NOTIFY(UAura_AttributeSet, PhysicalResistance, COND_None, REPNOTIFY_Always);
}

void UAura_AttributeSet::PreAttributeChange(const FGameplayAttribute& Attribute, float& NewValue)
{
	Super::PreAttributeChange(Attribute, NewValue);

	if (Attribute == GetHealthAttribute())
	{
		NewValue = FMath::Clamp(NewValue, 0.f, GetMaxHealth());
	}
	
	if (Attribute == GetManaAttribute())
	{
		NewValue = FMath::Clamp(NewValue, 0.f, GetMaxMana());
	}
}

void UAura_AttributeSet::SetEffectProperties(const FGameplayEffectModCallbackData& Data, FEffectProperties& OutProps) const
{
	// Source = Causer of the effect, Target = target of the effect (owner of this AS)
	OutProps.EffectContextHandle = Data.EffectSpec.GetContext();
	
	OutProps.SourceAsc = OutProps.EffectContextHandle.GetOriginalInstigatorAbilitySystemComponent();
	if (IsValid(OutProps.SourceAsc) && OutProps.SourceAsc->AbilityActorInfo.IsValid() && OutProps.SourceAsc->AbilityActorInfo->AvatarActor.IsValid())
	{
		OutProps.SourceAvatarActor = OutProps.SourceAsc->AbilityActorInfo->AvatarActor.Get();
		OutProps.SourceController = OutProps.SourceAsc->AbilityActorInfo->PlayerController.Get();
		
		if (OutProps.SourceController == nullptr && OutProps.SourceAvatarActor != nullptr)
		{
			if (const APawn* Pawn = Cast<APawn>(OutProps.SourceAvatarActor))
			{
				OutProps.SourceController = Pawn->GetController();
			}
		}
		
		if (OutProps.SourceController)
		{
			OutProps.SourceCharacter = Cast<ACharacter>(OutProps.SourceController->GetPawn());
		}
	}

	if (Data.Target.AbilityActorInfo.IsValid() && Data.Target.AbilityActorInfo->AvatarActor.IsValid())
	{
		OutProps.TargetAvatarActor = Data.Target.AbilityActorInfo->AvatarActor.Get();
		OutProps.TargetController = Data.Target.AbilityActorInfo->PlayerController.Get();
		OutProps.TargetCharacter = Cast<ACharacter>(OutProps.TargetAvatarActor);
		OutProps.TargetAsc = UAbilitySystemBlueprintLibrary::GetAbilitySystemComponent(OutProps.TargetAvatarActor);
	}
}

void UAura_AttributeSet::PostGameplayEffectExecute(const FGameplayEffectModCallbackData& Data)
{
	Super::PostGameplayEffectExecute(Data);
	
	FEffectProperties Props;
	SetEffectProperties(Data, Props);
	
	if (Props.TargetCharacter->Implements<UCombatInterface>() && ICombatInterface::Execute_IsDead(Props.TargetCharacter)) return;
	
	if (Data.EvaluatedData.Attribute == GetHealthAttribute())
	{
		SetHealth(FMath::Clamp(GetHealth(),0,GetMaxHealth()));
	}
	
	if (Data.EvaluatedData.Attribute == GetManaAttribute())
	{
		SetMana(FMath::Clamp(GetMana(),0,GetMaxMana()));
	}
	
	if (Data.EvaluatedData.Attribute == GetIncomingDamageAttribute())
	{
		HandleIncomingDamage(Props);
	}
	
	if (Data.EvaluatedData.Attribute == GetIncomingXPAttribute())
	{
		HandleIncomingXP(Props);
	}
}

void UAura_AttributeSet::HandleIncomingDamage(const FEffectProperties& Props)
{
	const float LocalIncomingDamage = GetIncomingDamage();
	SetIncomingDamage(0.f);
	
	if (LocalIncomingDamage > 0.f)
	{
		const float NewHealth = GetHealth() - LocalIncomingDamage;
		SetHealth(FMath::Clamp(NewHealth,0,GetMaxHealth()));
		const bool bFatal = NewHealth <= 0.f;
		
		if (bFatal)
		{
			if (const TScriptInterface<ICombatInterface> CombatInterface = Props.TargetAvatarActor)
			{
				CombatInterface->Die(UAura_AbilitySystemLibrary::GetDeathImpulse(Props.EffectContextHandle));
			}
			SendXPEvent(Props);
		}
		else
		{
			if (Props.TargetCharacter->Implements<UCombatInterface>() &&
				!ICombatInterface::Execute_GetIsBeingShocked(Props.TargetCharacter))
			{
				FGameplayTagContainer TagContainer;
				TagContainer.AddTag(FAura_GameplayTags::Get().HitReact);
				Props.TargetAsc->TryActivateAbilitiesByTag(TagContainer);
			}
			
			const FVector& KnockbackForce = UAura_AbilitySystemLibrary::GetKnockbackForce(Props.EffectContextHandle);
			if (!KnockbackForce.IsNearlyZero(1.f))
			{
				Props.TargetCharacter->LaunchCharacter(KnockbackForce, true, true);
			}
		}
			
		const bool bBlockedHit = UAura_AbilitySystemLibrary::IsBlockedHit(Props.EffectContextHandle);
		const bool bCriticalHit = UAura_AbilitySystemLibrary::IsCriticalHit(Props.EffectContextHandle);
		ShowFloatingDamageText(Props, LocalIncomingDamage, bBlockedHit, bCriticalHit);
		if (UAura_AbilitySystemLibrary::IsSuccessfulDebuff(Props.EffectContextHandle))
		{
			Debuff(Props);
		}
	}
}

void UAura_AttributeSet::HandleIncomingXP(const FEffectProperties& Props)
{
	const float LocalIncomingXP = GetIncomingXP();
	SetIncomingXP(0.f);
		
	// Source character is the owner since GA_ListenForEvents apply GE_EventBasedEffect, adding to IncomingXP
	if (Props.SourceCharacter->Implements<UPlayerInterface>() && Props.SourceCharacter->Implements<UCombatInterface>())
	{
		IPlayerInterface::Execute_AddToXP(Props.SourceCharacter ,LocalIncomingXP);
			
		const int32 CurrentLevel = ICombatInterface::Execute_GetCharacterLevel(Props.SourceCharacter);
		const int32 CurrentXP = IPlayerInterface::Execute_GetXP(Props.SourceCharacter);
			
		const int32 NewLevel = IPlayerInterface::Execute_FindLevelFromXP(Props.SourceCharacter, CurrentXP + LocalIncomingXP);
			
		if (const int32 NumberOfLevelUps = NewLevel - CurrentLevel > 0)
		{
			IPlayerInterface::Execute_AddToPlayerLevel(Props.SourceCharacter, NumberOfLevelUps);
			
			int32 AttributePointsReward = 0 ;
			int32 SpellPointsReward = 0; 
			for (int32 i = 0; i < NumberOfLevelUps; ++i)
			{
				AttributePointsReward += IPlayerInterface::Execute_GetAttributePointsReward(Props.SourceCharacter, CurrentLevel + i);
				SpellPointsReward = IPlayerInterface::Execute_GetSpellPointsReward(Props.SourceCharacter, CurrentLevel + i);
			}
				
			IPlayerInterface::Execute_AddToAttributePoints(Props.SourceCharacter, AttributePointsReward);
			IPlayerInterface::Execute_AddToSpellPoints(Props.SourceCharacter, SpellPointsReward);
				
			IPlayerInterface::Execute_LevelUp(Props.SourceCharacter);
			bTopOffHealth = true;
			bTopOffMana = true;
		}
	}
}

void UAura_AttributeSet::Debuff(const FEffectProperties& Props)
{
	const FAura_GameplayTags& GameplayTags = FAura_GameplayTags::Get();
	FGameplayEffectContextHandle EffectContextHandle = Props.SourceAsc->MakeEffectContext();
	EffectContextHandle.AddSourceObject(Props.SourceAvatarActor);
	
	const float DebuffDamage = UAura_AbilitySystemLibrary::GetDebuffDamage(Props.EffectContextHandle);
	const float DebuffDuration = UAura_AbilitySystemLibrary::GetDebuffDuration(Props.EffectContextHandle);
	const float DebuffFrequency = UAura_AbilitySystemLibrary::GetDebuffFrequency(Props.EffectContextHandle);
	
	const FGameplayTag DamageType = UAura_AbilitySystemLibrary::GetDamageType(Props.EffectContextHandle);
	const FString DebuffName = FString::Printf(TEXT("DynamicDebuff_%s"), *DamageType.ToString());
	
	UGameplayEffect* DebuffEffect = NewObject<UGameplayEffect>(GetTransientPackage(), FName(DebuffName));
	
	DebuffEffect->DurationPolicy = EGameplayEffectDurationType::HasDuration;
	DebuffEffect->Period = DebuffFrequency;
	DebuffEffect->DurationMagnitude = FScalableFloat(DebuffDuration);
	
	/*
	 *Granting the Debuff Tag for future implementation
	 */
	//DebuffEffect->InheritableOwnedTagsContainer.AddTag(GameplayTags.DamageToDebuffTagsMap[DamageType]); => Deprecated
	FInheritedTagContainer GrantedTags;
	const FGameplayTag DebuffTag = GameplayTags.DamageToDebuffTagsMap[DamageType];
	GrantedTags.AddTag(DebuffTag);
	if (DebuffTag.MatchesTagExact(GameplayTags.Debuff_Stun))
	{
		GrantedTags.AddTag(GameplayTags.Player_Block_CursorTrace);
		GrantedTags.AddTag(GameplayTags.Player_Block_InputHeld);
		GrantedTags.AddTag(GameplayTags.Player_Block_InputPressed);
		GrantedTags.AddTag(GameplayTags.Player_Block_InputReleased);
	}
	UTargetTagsGameplayEffectComponent& TargetTagsComponent = 
		DebuffEffect->FindOrAddComponent<UTargetTagsGameplayEffectComponent>();
	TargetTagsComponent.SetAndApplyTargetTagChanges(GrantedTags);
	
	PRAGMA_DISABLE_DEPRECATION_WARNINGS
	DebuffEffect->StackingType = EGameplayEffectStackingType::AggregateBySource;
	PRAGMA_ENABLE_DEPRECATION_WARNINGS
	
	DebuffEffect->StackLimitCount = 1;
	
	const int32 Index = DebuffEffect->Modifiers.Num();
	DebuffEffect->Modifiers.Add(FGameplayModifierInfo());
	FGameplayModifierInfo& ModifierInfo = DebuffEffect->Modifiers[Index];
	ModifierInfo.ModifierMagnitude = FScalableFloat(DebuffDamage);
	ModifierInfo.ModifierOp = EGameplayModOp::Additive;
	ModifierInfo.Attribute = GetIncomingDamageAttribute();
	
	if (FGameplayEffectSpec* MutableSpec = new FGameplayEffectSpec(DebuffEffect, EffectContextHandle, 1))
	{
		FAura_GameplayEffectContext* AuraContext = static_cast<FAura_GameplayEffectContext*>(EffectContextHandle.Get());
		const TSharedPtr<FGameplayTag> DebuffDamageType = MakeShared<FGameplayTag>(DamageType);
		AuraContext->SetDamageType(DebuffDamageType);
		Props.TargetAsc->ApplyGameplayEffectSpecToSelf(*MutableSpec);
	}
}

void UAura_AttributeSet::PostAttributeChange(const FGameplayAttribute& Attribute, float OldValue, float NewValue)
{
	Super::PostAttributeChange(Attribute, OldValue, NewValue);
	
	if (Attribute == GetMaxHealthAttribute() && bTopOffHealth)
	{
		SetHealth(GetMaxHealth());
		bTopOffHealth = false;
	}
	if (Attribute == GetMaxManaAttribute() && bTopOffMana)
	{
		SetMana(GetMaxMana());
		bTopOffMana = false;
	}
}

void UAura_AttributeSet::ShowFloatingDamageText(const FEffectProperties& Props, float DamageAmount, bool bBlockedHit, bool bCriticalHit) const
{
	if (Props.SourceCharacter != Props.TargetCharacter)
	{
		if (AAura_PlayerController* PC = Cast<AAura_PlayerController>(Props.SourceCharacter->Controller))
		{
			PC->ShowDamageNumber(DamageAmount,Props.TargetCharacter, bBlockedHit, bCriticalHit);
			return;
		}
		
		if (AAura_PlayerController* PC = Cast<AAura_PlayerController>(Props.TargetCharacter->Controller))
		{
			PC->ShowDamageNumber(DamageAmount,Props.TargetCharacter, bBlockedHit, bCriticalHit);
		}
	}
}

void UAura_AttributeSet::SendXPEvent(const FEffectProperties& Props)
{
	if (Props.TargetCharacter->Implements<UCombatInterface>())
	{
		const int32 TargetLevel = ICombatInterface::Execute_GetCharacterLevel(Props.TargetCharacter);
		const ECharacterClass TargetClass = ICombatInterface::Execute_GetCharacterClass(Props.TargetCharacter);
		const int32 XPReward = UAura_AbilitySystemLibrary::GetXPRewardForClassAndLevel(Props.TargetCharacter,TargetClass,TargetLevel);
		
		const FAura_GameplayTags& GameplayTags = FAura_GameplayTags::Get();
		FGameplayEventData Payload;
		Payload.EventTag = GameplayTags.Attributes_Meta_IncomingXP;
		Payload.EventMagnitude = XPReward;
		
		UAbilitySystemBlueprintLibrary::SendGameplayEventToActor(Props.SourceCharacter, GameplayTags.Attributes_Meta_IncomingXP, Payload);
	}
	
}


// Primary Attributes
void UAura_AttributeSet::OnRep_Strength(const FGameplayAttributeData& OldStrength) const
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(UAura_AttributeSet,Strength,OldStrength);
}

void UAura_AttributeSet::OnRep_Intelligence(const FGameplayAttributeData& OldIntelligence) const
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(UAura_AttributeSet,Intelligence,OldIntelligence);
}

void UAura_AttributeSet::OnRep_Resilience(const FGameplayAttributeData& OldResilience) const
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(UAura_AttributeSet,Resilience,OldResilience);
}

void UAura_AttributeSet::OnRep_Vigor(const FGameplayAttributeData& OldVigor) const
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(UAura_AttributeSet,Vigor,OldVigor);
}

// Vital Attributes
void UAura_AttributeSet::OnRep_Health(const FGameplayAttributeData& OldHealth) const
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(UAura_AttributeSet,Health,OldHealth)
}

void UAura_AttributeSet::OnRep_Mana(const FGameplayAttributeData& OldMana) const
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(UAura_AttributeSet,Mana,OldMana)
}

// Secondary Attributes
void UAura_AttributeSet::OnRep_MaxHealth(const FGameplayAttributeData& OldMaxHealth) const
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(UAura_AttributeSet,MaxHealth,OldMaxHealth)
}

void UAura_AttributeSet::OnRep_MaxMana(const FGameplayAttributeData& OldMaxMana) const
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(UAura_AttributeSet,MaxMana,OldMaxMana)
}

void UAura_AttributeSet::OnRep_Armor(const FGameplayAttributeData& OldArmor) const
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(UAura_AttributeSet,Armor,OldArmor)
}

void UAura_AttributeSet::OnRep_ArmorPenetration(const FGameplayAttributeData& OldArmorPenetration) const
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(UAura_AttributeSet,ArmorPenetration,OldArmorPenetration)
}

void UAura_AttributeSet::OnRep_BlockChance(const FGameplayAttributeData& OldBlockChance) const
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(UAura_AttributeSet,BlockChance,OldBlockChance)
}

void UAura_AttributeSet::OnRep_CriticalHitChance(const FGameplayAttributeData& OldCriticalHitChance) const
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(UAura_AttributeSet,CriticalHitChance,OldCriticalHitChance)
}

void UAura_AttributeSet::OnRep_CriticalHitDamage(const FGameplayAttributeData& OldCriticalHitDamage) const
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(UAura_AttributeSet,CriticalHitDamage,OldCriticalHitDamage)
}

void UAura_AttributeSet::OnRep_CriticalHitResistance(const FGameplayAttributeData& OldCriticalHitResistance) const
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(UAura_AttributeSet,CriticalHitResistance,OldCriticalHitResistance)
}

void UAura_AttributeSet::OnRep_HealthRegeneration(const FGameplayAttributeData& OldHealthRegeneration) const
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(UAura_AttributeSet,HealthRegeneration,OldHealthRegeneration)
}

void UAura_AttributeSet::OnRep_ManaRegeneration(const FGameplayAttributeData& OldManaRegeneration) const
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(UAura_AttributeSet,ManaRegeneration,OldManaRegeneration)
}

// Secondary (Resistance Attributes)
void UAura_AttributeSet::OnRep_FireResistance(const FGameplayAttributeData& OldFireResistance) const
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(UAura_AttributeSet, FireResistance, OldFireResistance)
}

void UAura_AttributeSet::OnRep_ArcaneResistance(const FGameplayAttributeData& OldArcaneResistance) const
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(UAura_AttributeSet, ArcaneResistance, OldArcaneResistance)
}

void UAura_AttributeSet::OnRep_LightningResistance(const FGameplayAttributeData& OldLightningResistance) const
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(UAura_AttributeSet, LightningResistance, OldLightningResistance)
}

void UAura_AttributeSet::OnRep_PhysicalResistance(const FGameplayAttributeData& OldPhysicalResistance) const
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(UAura_AttributeSet, PhysicalResistance, OldPhysicalResistance)
}
