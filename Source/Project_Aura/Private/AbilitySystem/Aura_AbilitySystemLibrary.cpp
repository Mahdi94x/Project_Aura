// Project by Mahdi94x based on Stephen Ulibarri's create a multiplayer RPG with Unreal Engine's Gameplay Ability System (GAS) Course.

#include "AbilitySystem/Aura_AbilitySystemLibrary.h"
#include "Aura_AbilityTypes.h"
#include "Aura_GameplayTags.h"
#include "Engine/OverlapResult.h"
#include "GameMode/Aura_GameModeBase.h"
#include "Interaction/CombatInterface.h"
#include "Kismet/GameplayStatics.h"
#include "PlayerState/Aura_PlayerState.h"
#include "UI/HUD/Aura_HUD.h"
#include "UI/WidgetController/Aura_BaseWidgetController.h"

bool UAura_AbilitySystemLibrary::MakeWidgetControllersParams(const UObject* WorldContextObject, FWidgetControllerParams& OutWCParams, AAura_HUD*& OutAuraHUD)
{
	
	if (APlayerController* PC = UGameplayStatics::GetPlayerController(WorldContextObject,0))
	{
		OutAuraHUD = Cast<AAura_HUD>(PC->GetHUD());
		
		if (OutAuraHUD)
		{
			AAura_PlayerState* PS = PC->GetPlayerState<AAura_PlayerState>();
			UAbilitySystemComponent* ASC = PS->GetAbilitySystemComponent();
			UAttributeSet* AS = PS->GetAttributeSet();
			OutWCParams = FWidgetControllerParams(PC,PS,ASC,AS);
			return true;
		}
	}
	return false;
}

UOverlayWidgetController* UAura_AbilitySystemLibrary::GetOverlayWidgetController(const UObject* WorldContextObject)
{
	FWidgetControllerParams WCParams;
	AAura_HUD* AuraHUD = nullptr;
	
	if (MakeWidgetControllersParams(WorldContextObject,WCParams,AuraHUD))
	{
		return AuraHUD->GetOverlayWidgetController(WCParams);
	}
	
	return nullptr;
}

UAttributeMenuWidgetController* UAura_AbilitySystemLibrary::GetAttributeMenuWidgetController(
	const UObject* WorldContextObject)
{
	FWidgetControllerParams WCParams;
	AAura_HUD* AuraHUD = nullptr;
	
	if (MakeWidgetControllersParams(WorldContextObject,WCParams,AuraHUD))
	{
		return AuraHUD->GetAttributeMenuWidgetController(WCParams);
	}
	
	return nullptr;
	
}

USpellMenuWidgetController* UAura_AbilitySystemLibrary::GetSpellMenuWidgetController(const UObject* WorldContextObject)
{
	FWidgetControllerParams WCParams;
	AAura_HUD* AuraHUD = nullptr;
	
	if (MakeWidgetControllersParams(WorldContextObject,WCParams,AuraHUD))
	{
		return AuraHUD->GetSpellMenuWidgetController(WCParams);
	}
	
	return nullptr;
}

void UAura_AbilitySystemLibrary::InitializeDefaultAttributes(const UObject* WorldContextObject,
                                                             ECharacterClass CharacterClass, float Level, UAbilitySystemComponent* Asc)
{
	UCharacterClassInfo* ClassInfoDa = GetCharacterClassInfoDa(WorldContextObject);
	FCharacterClassDefaultInfo ClassDefaultInfoStruct =  ClassInfoDa->GetClassDefaultInfo(CharacterClass);
	const AActor* AvatarActor = Asc->GetAvatarActor(); /*MaxHealth - MaxMana Calculations*/
	
	FGameplayEffectContextHandle PrimaryContext = Asc->MakeEffectContext();
	PrimaryContext.AddSourceObject(AvatarActor);
	const FGameplayEffectSpecHandle PrimarySpec = Asc->MakeOutgoingSpec(ClassDefaultInfoStruct.PrimaryAttributesEffect, Level, PrimaryContext);
	Asc->ApplyGameplayEffectSpecToSelf(*PrimarySpec.Data.Get());
	
	FGameplayEffectContextHandle SecondaryContext = Asc->MakeEffectContext();
	SecondaryContext.AddSourceObject(AvatarActor);
	const FGameplayEffectSpecHandle SecondarySpec = Asc->MakeOutgoingSpec(ClassInfoDa->SecondaryAttributesEffect, Level, SecondaryContext);
	Asc->ApplyGameplayEffectSpecToSelf(*SecondarySpec.Data.Get());
	
	FGameplayEffectContextHandle VitalContext = Asc->MakeEffectContext();
	VitalContext.AddSourceObject(AvatarActor);
	const FGameplayEffectSpecHandle VitalSpec = Asc->MakeOutgoingSpec(ClassInfoDa->VitalAttributesEffect, Level, VitalContext);
	Asc->ApplyGameplayEffectSpecToSelf(*VitalSpec.Data.Get());
	
}

void UAura_AbilitySystemLibrary::AddCharacterAbilities(const UObject* WorldContextObject, UAbilitySystemComponent* Asc, ECharacterClass CharacterClass)
{
	if (UCharacterClassInfo* ClassInfoDa = GetCharacterClassInfoDa(WorldContextObject))
	{
		for (const TSubclassOf<UGameplayAbility> AbilityClass : ClassInfoDa->CommonAbilities)
		{
			FGameplayAbilitySpec AbilitySpec =  FGameplayAbilitySpec(AbilityClass,1);
			Asc->GiveAbility(AbilitySpec);
		}
		
		for (TSubclassOf<UGameplayAbility> StarUpAbility : ClassInfoDa->GetClassDefaultInfo(CharacterClass).StartUpAbilities)
		{
			if (Asc->GetAvatarActor()->Implements<UCombatInterface>())
			{
				FGameplayAbilitySpec AbilitySpec =  FGameplayAbilitySpec(StarUpAbility, ICombatInterface::Execute_GetCharacterLevel(Asc->GetAvatarActor()));
				Asc->GiveAbility(AbilitySpec);
			}
		}
	}
}

int32 UAura_AbilitySystemLibrary::GetXPRewardForClassAndLevel(const UObject* WorldContextObject,
	ECharacterClass CharacterClass, int32 CharacterLevel)
{
	UCharacterClassInfo* ClassInfoDa = GetCharacterClassInfoDa(WorldContextObject);
	if (ClassInfoDa == nullptr) return 0;
	
	FCharacterClassDefaultInfo Info = ClassInfoDa->GetClassDefaultInfo(CharacterClass);
	float XPReward = Info.XPReward.GetValueAtLevel(CharacterLevel);
	
	return static_cast<int32>(XPReward);
}

UCharacterClassInfo* UAura_AbilitySystemLibrary::GetCharacterClassInfoDa(const UObject* WorldContextObject)
{
	const AAura_GameModeBase* AuraGameMode = Cast<AAura_GameModeBase>(UGameplayStatics::GetGameMode(WorldContextObject));
	if (AuraGameMode == nullptr) return nullptr;
	return AuraGameMode->CharacterClassInfo;
}

UAbilityInfo* UAura_AbilitySystemLibrary::GetAbilityInfoDa(const UObject* WorldContextObject)
{
	const AAura_GameModeBase* AuraGameMode = Cast<AAura_GameModeBase>(UGameplayStatics::GetGameMode(WorldContextObject));
	if (AuraGameMode == nullptr) return nullptr;
	return AuraGameMode->AbilityInfo;
}

bool UAura_AbilitySystemLibrary::IsBlockedHit(const FGameplayEffectContextHandle& EffectContextHandle)
{
	if (const FAura_GameplayEffectContext* AuraContext = static_cast<const FAura_GameplayEffectContext*>(EffectContextHandle.Get()))
	{
		return AuraContext->GetBlockedHit();
	}
	return false;
}

bool UAura_AbilitySystemLibrary::IsCriticalHit(const FGameplayEffectContextHandle& EffectContextHandle)
{
	if (const FAura_GameplayEffectContext* AuraContext = static_cast<const FAura_GameplayEffectContext*>(EffectContextHandle.Get()))
	{
		return AuraContext->GetCriticalHit();
	}
	return false;
}

bool UAura_AbilitySystemLibrary::IsSuccessfulDebuff(const FGameplayEffectContextHandle& EffectContextHandle)
{
	if (const FAura_GameplayEffectContext* AuraContext = static_cast<const FAura_GameplayEffectContext*>(EffectContextHandle.Get()))
	{
		return AuraContext->GetIsSuccessfulDebuff();
	}
	return false;
}

float UAura_AbilitySystemLibrary::GetDebuffDamage(const FGameplayEffectContextHandle& EffectContextHandle)
{
	if (const FAura_GameplayEffectContext* AuraContext = static_cast<const FAura_GameplayEffectContext*>(EffectContextHandle.Get()))
	{
		return AuraContext->GetDebuffDamage();
	}
	return false;
}

float UAura_AbilitySystemLibrary::GetDebuffDuration(const FGameplayEffectContextHandle& EffectContextHandle)
{
	if (const FAura_GameplayEffectContext* AuraContext = static_cast<const FAura_GameplayEffectContext*>(EffectContextHandle.Get()))
	{
		return AuraContext->GetDebuffDuration();
	}
	return false;
}

float UAura_AbilitySystemLibrary::GetDebuffFrequency(const FGameplayEffectContextHandle& EffectContextHandle)
{
	if (const FAura_GameplayEffectContext* AuraContext = static_cast<const FAura_GameplayEffectContext*>(EffectContextHandle.Get()))
	{
		return AuraContext->GetDebuffFrequency();
	}
	return false;
}

FGameplayTag UAura_AbilitySystemLibrary::GetDamageType(const FGameplayEffectContextHandle& EffectContextHandle)
{
	if (const FAura_GameplayEffectContext* AuraContext = static_cast<const FAura_GameplayEffectContext*>(EffectContextHandle.Get()))
	{
		if (AuraContext->GetDamageType().IsValid())
		{
			return *AuraContext->GetDamageType();
		}
	}
	return FGameplayTag();
}

FVector UAura_AbilitySystemLibrary::GetDeathImpulse(const FGameplayEffectContextHandle& EffectContextHandle)
{
	if (const FAura_GameplayEffectContext* AuraContext = static_cast<const FAura_GameplayEffectContext*>(EffectContextHandle.Get()))
	{
		return AuraContext->GetDeathImpulse();
	}
	return FVector::ZeroVector;
}

FVector UAura_AbilitySystemLibrary::GetKnockbackForce(const FGameplayEffectContextHandle& EffectContextHandle)
{
	if (const FAura_GameplayEffectContext* AuraContext = static_cast<const FAura_GameplayEffectContext*>(EffectContextHandle.Get()))
	{
		return AuraContext->GetKnockbackForce();
	}
	return FVector::ZeroVector;
}

void UAura_AbilitySystemLibrary::SetIsBlockedHit(FGameplayEffectContextHandle& EffectContextHandle, bool bIsBlockedHit)
{
	if (FAura_GameplayEffectContext* AuraContext = static_cast<FAura_GameplayEffectContext*>(EffectContextHandle.Get()))
	{
		AuraContext->SetBlockedHit(bIsBlockedHit);
	}
}

void UAura_AbilitySystemLibrary::SetIsCriticalHit(FGameplayEffectContextHandle& EffectContextHandle,
	bool bIsCriticalHit)
{
	if (FAura_GameplayEffectContext* AuraContext = static_cast<FAura_GameplayEffectContext*>(EffectContextHandle.Get()))
	{
		AuraContext->SetCriticalHit(bIsCriticalHit);
	}
}

void UAura_AbilitySystemLibrary::SetIsSuccessfulDebuff(FGameplayEffectContextHandle& EffectContextHandle,
	bool bInSuccessDebuff)
{
	if (FAura_GameplayEffectContext* AuraContext = static_cast<FAura_GameplayEffectContext*>(EffectContextHandle.Get()))
	{
		AuraContext->SetIsSuccessfulDebuff(bInSuccessDebuff);
	}
}

void UAura_AbilitySystemLibrary::SetDebuffDamage(FGameplayEffectContextHandle& EffectContextHandle, float InDamage)
{
	if (FAura_GameplayEffectContext* AuraContext = static_cast<FAura_GameplayEffectContext*>(EffectContextHandle.Get()))
	{
		AuraContext->SetDebuffDamage(InDamage);
	}
}

void UAura_AbilitySystemLibrary::SetDebuffDuration(FGameplayEffectContextHandle& EffectContextHandle, float InDuration)
{
	if (FAura_GameplayEffectContext* AuraContext = static_cast<FAura_GameplayEffectContext*>(EffectContextHandle.Get()))
	{
		AuraContext->SetDebuffDuration(InDuration);
	}
}

void UAura_AbilitySystemLibrary::SetDebuffFrequency(FGameplayEffectContextHandle& EffectContextHandle,
	float InFrequency)
{
	if (FAura_GameplayEffectContext* AuraContext = static_cast<FAura_GameplayEffectContext*>(EffectContextHandle.Get()))
	{
		AuraContext->SetDebuffFrequency(InFrequency);
	}
}

void UAura_AbilitySystemLibrary::SetDamageType(FGameplayEffectContextHandle& EffectContextHandle,
const FGameplayTag& InDamageType)
{
	if (FAura_GameplayEffectContext* AuraContext = static_cast<FAura_GameplayEffectContext*>(EffectContextHandle.Get()))
	{
		const TSharedPtr<FGameplayTag> DamageTag = MakeShared<FGameplayTag>(InDamageType);
		AuraContext->SetDamageType(DamageTag);
	}
}

void UAura_AbilitySystemLibrary::SetDeathImpulse(FGameplayEffectContextHandle& EffectContextHandle,
	const FVector& InDeathImpulse)
{
	if (FAura_GameplayEffectContext* AuraContext = static_cast<FAura_GameplayEffectContext*>(EffectContextHandle.Get()))
	{
		AuraContext->SetDeathImpulse(InDeathImpulse);
	}
}

void UAura_AbilitySystemLibrary::SetKnockbackForce(FGameplayEffectContextHandle& EffectContextHandle,
	const FVector& InKnockbackForce)
{
	if (FAura_GameplayEffectContext* AuraContext = static_cast<FAura_GameplayEffectContext*>(EffectContextHandle.Get()))
	{
		AuraContext->SetKnockbackForce(InKnockbackForce);
	}
}

void UAura_AbilitySystemLibrary::GetLivePlayersWithinRadius(const UObject* WorldContextObject,
                                                            TArray<AActor*>& OutOverlappingActors, const TArray<AActor*>& ActorsToIgnore, float Radius,
                                                            const FVector& SphereOrigin)
{
	FCollisionQueryParams SphereParams;
	SphereParams.AddIgnoredActors(ActorsToIgnore);
	
	if (const UWorld* World = GEngine->GetWorldFromContextObject(WorldContextObject, EGetWorldErrorMode::LogAndReturnNull))
	{
		TArray<FOverlapResult> Overlaps;
		World->OverlapMultiByObjectType(Overlaps,
			SphereOrigin,
			FQuat::Identity,
			FCollisionObjectQueryParams(FCollisionObjectQueryParams::InitType::AllDynamicObjects),
			FCollisionShape::MakeSphere(Radius),
			SphereParams
		);
		
		for (FOverlapResult& Overlap : Overlaps)
		{
			if (Overlap.GetActor()->Implements<UCombatInterface>()&& !ICombatInterface::Execute_IsDead(Overlap.GetActor()))
			{
				OutOverlappingActors.AddUnique(ICombatInterface::Execute_GetAvatar(Overlap.GetActor()));
			}
		}
	}
}

void UAura_AbilitySystemLibrary::GetClosestTargets(int32 MaxTargets, const TArray<AActor*>& Actors,
	TArray<AActor*>& OutClosestTargets, const FVector& Origin)
{
	if (Actors.Num() <= MaxTargets)
	{
		OutClosestTargets = Actors;
		return;
	}
	
	TArray<AActor*> ActorToCheck = Actors;
	int32 NumTargetsFound = 0;
	
	while (NumTargetsFound < MaxTargets)
	{
		if (ActorToCheck.Num() == 0.f) break;
		
		double ClosestDistance = TNumericLimits<double>::Max();
		AActor* ClosestActor;
		
		for (AActor* PotentialActor : ActorToCheck)
		{
			const double Distance = (PotentialActor->GetActorLocation() - Origin).Length();
			if (Distance < ClosestDistance)
			{
				ClosestDistance = Distance;
				ClosestActor = PotentialActor;
			}
		}
		OutClosestTargets.AddUnique(ClosestActor);
		ActorToCheck.Remove(ClosestActor);
		++NumTargetsFound;
	}
}

bool UAura_AbilitySystemLibrary::IsNotFriend(AActor* FirstActor, AActor* SecondActor)
{
	const bool bBothArePlayer = FirstActor->ActorHasTag(FName("Player")) && SecondActor->ActorHasTag(FName("Player"));
	const bool bBothAreEnemy = FirstActor->ActorHasTag(FName("Enemy")) && SecondActor->ActorHasTag(FName("Enemy"));
	
	const bool bIsFriend = bBothArePlayer || bBothAreEnemy;
	
	return !bIsFriend;
}

FGameplayEffectContextHandle UAura_AbilitySystemLibrary::ApplyDamageEffect(
	const FDamageEffectParams& DamageEffectParams)
{
	const AActor* SourceAvatarActor = DamageEffectParams.SourceAsc->GetAvatarActor();
	const FAura_GameplayTags GameplayTags = FAura_GameplayTags::Get();
	
	FGameplayEffectContextHandle EffectContextHandle = DamageEffectParams.SourceAsc->MakeEffectContext();
	
	EffectContextHandle.AddSourceObject(SourceAvatarActor);
	SetDeathImpulse(EffectContextHandle, DamageEffectParams.DeathImpulse);
	SetKnockbackForce(EffectContextHandle, DamageEffectParams.KnockbackForce);
	
	const FGameplayEffectSpecHandle SpecHandle = DamageEffectParams.SourceAsc->MakeOutgoingSpec
	(DamageEffectParams.DamageGameplayEffectClass, DamageEffectParams.AbilityLevel,EffectContextHandle);
	
	UAbilitySystemBlueprintLibrary::AssignTagSetByCallerMagnitude(SpecHandle, DamageEffectParams.DamageType,DamageEffectParams.BaseDamage);
	UAbilitySystemBlueprintLibrary::AssignTagSetByCallerMagnitude(SpecHandle, GameplayTags.Debuff_Chance, DamageEffectParams.DebuffChance);
	UAbilitySystemBlueprintLibrary::AssignTagSetByCallerMagnitude(SpecHandle, GameplayTags.Debuff_Damage, DamageEffectParams.DebuffDamage);
	UAbilitySystemBlueprintLibrary::AssignTagSetByCallerMagnitude(SpecHandle, GameplayTags.Debuff_Frequency, DamageEffectParams.DebuffFrequency);
	UAbilitySystemBlueprintLibrary::AssignTagSetByCallerMagnitude(SpecHandle, GameplayTags.Debuff_Duration, DamageEffectParams.DebuffDuration);
	
	DamageEffectParams.TargetAsc->ApplyGameplayEffectSpecToSelf(*SpecHandle.Data);
	
	return EffectContextHandle;
}

TArray<FRotator> UAura_AbilitySystemLibrary::EvenlySpacedRotators(const FVector& Forward, const FVector& Axis,
	float SpreadAngle, int32 NumRotators)
{
	TArray<FRotator> Rotators;
	const FVector LeftOfSpread = Forward.RotateAngleAxis(-SpreadAngle / 2.f, Axis);
	
	if (NumRotators > 1)
	{
		const float DeltaSpread  = SpreadAngle / (NumRotators - 1);
		for (int32 i = 0; i < NumRotators; i++)
		{
			const FVector Direction = LeftOfSpread.RotateAngleAxis(DeltaSpread * i, Axis);
			Rotators.Add(Direction.Rotation());
		}
	}
	else
	{
		Rotators.Add(Forward.Rotation());
	}
	
	return Rotators;
}

TArray<FVector> UAura_AbilitySystemLibrary::EvenlySpacedVectors(const FVector& Forward, const FVector& Axis,
	float SpreadAngle, int32 NumVectors)
{
	TArray<FVector> Vectors;
	const FVector LeftOfSpread = Forward.RotateAngleAxis(-SpreadAngle / 2.f, Axis);
	
	if (NumVectors > 1)
	{
		const float DeltaSpread  = SpreadAngle / (NumVectors - 1);
		for (int32 i = 0; i < NumVectors; i++)
		{
			const FVector Direction = LeftOfSpread.RotateAngleAxis(DeltaSpread * i, Axis);
			Vectors.Add(Direction);
		}
	}
	else
	{
		Vectors.Add(Forward);
	}
	
	return Vectors;
}


