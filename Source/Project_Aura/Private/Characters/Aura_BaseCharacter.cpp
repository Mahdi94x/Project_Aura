// Project by Mahdi94x based on Stephen Ulibarri's create a multiplayer RPG with Unreal Engine's Gameplay Ability System (GAS) Course.

#include "Characters/Aura_BaseCharacter.h"
#include "AbilitySystemComponent.h"
#include "Aura_GameplayTags.h"
#include "AbilitySystem/Aura_AbilitySystemComponent.h"
#include "AbilitySystem/Debuff/Debuff_NiagaraComponent.h"
#include "AbilitySystem/Passive/Passive_NiagaraComponent.h"
#include "Components/CapsuleComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Kismet/GameplayStatics.h"
#include "Net/UnrealNetwork.h"
#include "Project_Aura/Project_Aura.h"

AAura_BaseCharacter::AAura_BaseCharacter()
{
	PrimaryActorTick.bCanEverTick = true;
	
	BurnDebuffComponent = CreateDefaultSubobject<UDebuff_NiagaraComponent>("BurnDebuffComponent");
	BurnDebuffComponent->SetupAttachment(GetRootComponent());
	BurnDebuffComponent->DebuffTag = FAura_GameplayTags::Get().Debuff_Burn;
	
	StunDebuffComponent = CreateDefaultSubobject<UDebuff_NiagaraComponent>("StunDebuffComponent");
	StunDebuffComponent->SetupAttachment(GetRootComponent());
	StunDebuffComponent->DebuffTag = FAura_GameplayTags::Get().Debuff_Stun;
	
	GetCapsuleComponent()->SetCollisionResponseToChannel(ECC_Camera, ECR_Ignore);
	GetCapsuleComponent()->SetGenerateOverlapEvents(false);
	
	GetMesh()->SetCollisionResponseToChannel(ECC_Camera, ECR_Ignore);
	GetMesh()->SetCollisionResponseToChannel(ECC_Projectile, ECR_Overlap);
	GetMesh()->SetGenerateOverlapEvents(true);
	
	Weapon = CreateDefaultSubobject<USkeletalMeshComponent>("Weapon");
	Weapon->SetupAttachment(GetMesh(), FName("WeaponHandSocket"));
	Weapon->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	
	EffectAttachComponent = CreateDefaultSubobject<USceneComponent>("EffectAttachPoint");
	EffectAttachComponent->SetupAttachment(GetRootComponent());
	
	HaloOfProtectionNiagaraComponent = CreateDefaultSubobject<UPassive_NiagaraComponent>("HaloOfProtectionNiagaraComponent");
	HaloOfProtectionNiagaraComponent->SetupAttachment(EffectAttachComponent);
	
	LifeSiphonNiagaraComponent = CreateDefaultSubobject<UPassive_NiagaraComponent>("LifeSiphonNiagaraComponent");
	LifeSiphonNiagaraComponent->SetupAttachment(EffectAttachComponent);
	
	ManaSiphonNiagaraComponent = CreateDefaultSubobject<UPassive_NiagaraComponent>("ManaSiphonNiagaraComponent");
	ManaSiphonNiagaraComponent->SetupAttachment(EffectAttachComponent);
}

int32 AAura_BaseCharacter::GetCharacterLevel_Implementation()
{
	return 0;
}

FVector AAura_BaseCharacter::GetCombatSocketLocation_Implementation(const FGameplayTag& SocketTag)
{
	for (const auto& Pair : TagToSocketsMap)
	{
		if (Pair.Key.MatchesTagExact(SocketTag))
		{
			if (!Weapon)
			{
				return GetMesh()->GetSocketLocation(Pair.Value);
			}
			return Weapon->GetSocketLocation(Pair.Value);
		}
	}
	return FVector();
}

UAnimMontage* AAura_BaseCharacter::GetHitReactMontage_Implementation()
{
	return this->HitReactMontage;
}

void AAura_BaseCharacter::Die(const FVector& DeathImpulse) /*Server Only*/
{
	Weapon->DetachFromComponent(FDetachmentTransformRules(EDetachmentRule::KeepWorld, true));
	MulticastHandleDeath(DeathImpulse);
}

void AAura_BaseCharacter::MulticastHandleDeath_Implementation(const FVector& DeathImpulse) /*Client and Server*/
{
	UGameplayStatics::PlaySoundAtLocation(this, DeathSound, GetActorLocation(), GetActorRotation());
	
	Weapon->SetSimulatePhysics(true);
	Weapon->SetEnableGravity(true);
	Weapon->SetCollisionEnabled(ECollisionEnabled::PhysicsOnly);
	Weapon->AddImpulse(DeathImpulse * 0.1f, NAME_None, true);
	
	GetMesh()->SetSimulatePhysics(true);
	GetMesh()->SetEnableGravity(true);
	GetMesh()->SetCollisionEnabled(ECollisionEnabled::PhysicsOnly);
	GetMesh()->SetCollisionResponseToChannel(ECC_WorldStatic, ECR_Block);
	GetMesh()->AddImpulse(DeathImpulse, NAME_None, true);

	GetCapsuleComponent()->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	Dissolve();
	bDead = true;
	BurnDebuffComponent->Deactivate();
	StunDebuffComponent->Deactivate();
	OnCharacterDeathDelegate.Broadcast(this);
}

bool AAura_BaseCharacter::IsDead_Implementation() const
{
	return this->bDead;
}

AActor* AAura_BaseCharacter::GetAvatar_Implementation()
{
	return this;
}

TArray<FTaggedMontage> AAura_BaseCharacter::GetAttackTaggedMontages_Implementation()
{
	return this->AttackMontages;
}

UNiagaraSystem* AAura_BaseCharacter::GetBloodEffect_Implementation()
{
	return this->BloodEffect;
}

FTaggedMontage AAura_BaseCharacter::GetTaggedMontageByTag_Implementation(const FGameplayTag& MontageTag)
{
	for (FTaggedMontage Montage : AttackMontages)
	{
		if (Montage.MontageTag.MatchesTagExact(MontageTag))
		{
			return Montage;
		}
	}
	return FTaggedMontage();
}

int32 AAura_BaseCharacter::GetMinionCount_Implementation()
{
	return this->MinionCount;
}

void AAura_BaseCharacter::UpdateMinionCount_Implementation(int32 Amount)
{
	this->MinionCount += Amount;
}

ECharacterClass AAura_BaseCharacter::GetCharacterClass_Implementation()
{
	return this->CharacterClass;
}

FOnAscRegisteredSignature& AAura_BaseCharacter::GetOnAscRegisteredDelegate()
{
	return this->OnAscRegisteredDelegate;
}

FOnCharacterDeathSignature& AAura_BaseCharacter::GetOnCharacterDeathDelegate()
{
	return this->OnCharacterDeathDelegate;
}

USkeletalMeshComponent* AAura_BaseCharacter::GetWeapon_Implementation()
{
	return this->Weapon;
}

void AAura_BaseCharacter::SetIsBeingShocked_Implementation(bool bIsBeingShocked)
{
	this->bBeingShocked = bIsBeingShocked;
}

bool AAura_BaseCharacter::GetIsBeingShocked_Implementation() const
{
	return this->bBeingShocked;
}

void AAura_BaseCharacter::Dissolve()
{
	if (IsValid(DissolveMatInst))
	{
		UMaterialInstanceDynamic* DynamicMatInst = UMaterialInstanceDynamic::Create(DissolveMatInst, this);
		GetMesh()->SetMaterial(0, DynamicMatInst);
		StartDissolveTimeline(DynamicMatInst);
	}
	
	if (IsValid(WeaponDissolveMatInst))
	{
		UMaterialInstanceDynamic* WeaponDynamicMatInst = UMaterialInstanceDynamic::Create(WeaponDissolveMatInst, this);
		Weapon->SetMaterial(0, WeaponDynamicMatInst);
		StartWeaponDissolveTimeline(WeaponDynamicMatInst);
	}
}

void AAura_BaseCharacter::StunTagChanged(const FGameplayTag CallbackTag, int32 NewCount)
{
	bIsStunned = NewCount > 0;
	GetCharacterMovement()->MaxWalkSpeed = bIsStunned ? 0.f : BaseWalkSpeed;
}

void AAura_BaseCharacter::OnRep_Stunned()
{
	
}

void AAura_BaseCharacter::OnRep_Burned()
{
	
}

void AAura_BaseCharacter::InitializeAbilityActorInfo()
{
	
}

void AAura_BaseCharacter::ApplyEffectToSelf(TSubclassOf<UGameplayEffect> GameplayEffectClass, float Level) const 
{
	check(IsValid(GetAbilitySystemComponent()));
	checkf(GameplayEffectClass, TEXT("Add Default Attribute GameplayEffect in the details panel"));
	FGameplayEffectContextHandle ContextHandle = GetAbilitySystemComponent()->MakeEffectContext();
	ContextHandle.AddSourceObject(this);
	const FGameplayEffectSpecHandle SpecHandle = GetAbilitySystemComponent()->MakeOutgoingSpec(GameplayEffectClass, Level,ContextHandle);
	GetAbilitySystemComponent()->ApplyGameplayEffectSpecToTarget(*SpecHandle.Data.Get(),GetAbilitySystemComponent());
}

void AAura_BaseCharacter::InitializeDefaultAttributes() const
{
	ApplyEffectToSelf(DefaultPrimaryAttributes, 1.f);
	ApplyEffectToSelf(DefaultSecondaryAttributes, 1.f);
	ApplyEffectToSelf(DefaultVitalAttributes, 1.f);
}

void AAura_BaseCharacter::AddCharacterAbilities()
{
	UAura_AbilitySystemComponent* AuraAsc = CastChecked<UAura_AbilitySystemComponent>(this->AbilitySystemComponent);
	if (!IsValid(AuraAsc)) return;
	if (!HasAuthority()) return;
	
	AuraAsc->GiveCharacterAbilities(this->StartupAbilitiesArray);
	AuraAsc->GiveCharacterPassiveAbilities(this->StartupPassiveAbilitiesArray);
}

UAbilitySystemComponent* AAura_BaseCharacter::GetAbilitySystemComponent() const
{
	return this->AbilitySystemComponent;
}

UAttributeSet* AAura_BaseCharacter::GetAttributeSet() const
{
	return this->AttributeSet;
}

void AAura_BaseCharacter::BeginPlay()
{
	Super::BeginPlay();
}

void AAura_BaseCharacter::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);
	EffectAttachComponent->SetWorldRotation(FRotator::ZeroRotator);
}

void AAura_BaseCharacter::GetLifetimeReplicatedProps(TArray<class FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);
	DOREPLIFETIME(AAura_BaseCharacter, bIsStunned);
	DOREPLIFETIME(AAura_BaseCharacter, bIsBurned);
	DOREPLIFETIME(AAura_BaseCharacter, bBeingShocked);
}


