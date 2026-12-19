// Project by Mahdi94x based on Stephen Ulibarri's create a multiplayer RPG with Unreal Engine's Gameplay Ability System (GAS) Course.

#include "AbilitySystem/Abilities/Aura_BeamSpell.h"

#include "AbilitySystem/Aura_AbilitySystemLibrary.h"
#include "GameFramework/Character.h"
#include "Kismet/KismetSystemLibrary.h"

void UAura_BeamSpell::StoreMouseDataInfo(const FHitResult& HitResult)
{
	if (HitResult.bBlockingHit)
	{
		MouseHitLocation = HitResult.ImpactPoint;
		MouseHitActor = HitResult.GetActor();
	}
	else
	{
		CancelAbility(CurrentSpecHandle, CurrentActorInfo, CurrentActivationInfo, true);
	}
}

void UAura_BeamSpell::StoreOwnerVariables()
{
	if (CurrentActorInfo)
	{
		OwnerPlayerController = CurrentActorInfo->PlayerController.Get();
		OwnerCharacter = Cast<ACharacter>(CurrentActorInfo->AvatarActor.Get());
	}
}

void UAura_BeamSpell::TraceFirstTarget(const FVector& BeamTargetLocation)
{
	check(OwnerCharacter);
	if (OwnerCharacter->Implements<UCombatInterface>())
	{
		if(const USkeletalMeshComponent* Weapon = ICombatInterface::Execute_GetWeapon(OwnerCharacter))
		{
			const FVector SocketLocation = Weapon->GetSocketLocation(FName("TipSocket"));
			TArray<AActor*> ActorsToIgnore;
			ActorsToIgnore.Add(OwnerCharacter);
			FHitResult HitResult;
			
			UKismetSystemLibrary::SphereTraceSingle(
				OwnerCharacter,
				SocketLocation,
				BeamTargetLocation,
				10.f,
				TraceTypeQuery1,
				false,
				ActorsToIgnore,
				EDrawDebugTrace::None,
				HitResult,
				true);
			
			if (HitResult.bBlockingHit)
			{
				MouseHitLocation = HitResult.ImpactPoint;
				MouseHitActor = HitResult.GetActor();
			}
		}
	}
	
	if (const TScriptInterface<ICombatInterface> CombatInterface = MouseHitActor)
	{
		if (!CombatInterface->GetOnCharacterDeathDelegate().IsAlreadyBound(this, &UAura_BeamSpell::PrimaryTargetDied))
		{
			CombatInterface->GetOnCharacterDeathDelegate().AddDynamic(this, &UAura_BeamSpell::PrimaryTargetDied);
		}
		
	}
}

void UAura_BeamSpell::StoreAdditionalTargets(TArray<AActor*>& OutAdditionalTargets)
{
	TArray<AActor*> ActorsToIgnore;
	ActorsToIgnore.Add(GetAvatarActorFromActorInfo());
	ActorsToIgnore.Add(MouseHitActor);
	
	TArray<AActor*> OverlappingActors;
	UAura_AbilitySystemLibrary::GetLivePlayersWithinRadius(
		GetAvatarActorFromActorInfo(),
		OverlappingActors,
		ActorsToIgnore,
		850.f,
		MouseHitActor->GetActorLocation()
	);
	
	int32 NumAdditionalTargets = FMath::Min(GetAbilityLevel() -1, MaxNumShockTargets);
	
	UAura_AbilitySystemLibrary::GetClosestTargets(
		NumAdditionalTargets,
		OverlappingActors, 
		OutAdditionalTargets, 
		MouseHitActor->GetActorLocation());
	
	for (AActor* Target : OutAdditionalTargets)
	{
		if (const TScriptInterface<ICombatInterface> CombatInterface = Target)
		{
			if (!CombatInterface->GetOnCharacterDeathDelegate().IsAlreadyBound(this, &UAura_BeamSpell::AdditionalTargetDied))
			{
				CombatInterface->GetOnCharacterDeathDelegate().AddDynamic(this, &UAura_BeamSpell::AdditionalTargetDied);
			}
		}
	}
}
