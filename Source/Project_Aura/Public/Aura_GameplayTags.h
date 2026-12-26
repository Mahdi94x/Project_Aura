// Project by Mahdi94x based on Stephen Ulibarri's create a multiplayer RPG with Unreal Engine's Gameplay Ability System (GAS) Course.

#pragma once

#include "CoreMinimal.h"
#include "GameplayTagContainer.h"
/*
 * Aura_GameplayTags
 * Singleton containing native gameplay tags
 */
struct FAura_GameplayTags
{
	static const FAura_GameplayTags& Get() {return GameplayTags;}
	static void InitializeNativeGameplayTags();

	/*Primary Attributes*/
	FGameplayTag Attributes_Primary_Strength;
	FGameplayTag Attributes_Primary_Intelligence;
	FGameplayTag Attributes_Primary_Resilience;
	FGameplayTag Attributes_Primary_Vigor;
	
	/*Secondary Attributes*/
	FGameplayTag Attributes_Secondary_Armor;
	FGameplayTag Attributes_Secondary_ArmorPenetration;
	FGameplayTag Attributes_Secondary_BlockChance;
	FGameplayTag Attributes_Secondary_CriticalHitChance;
	FGameplayTag Attributes_Secondary_CriticalHitDamage;
	FGameplayTag Attributes_Secondary_CriticalHitResistance;
	FGameplayTag Attributes_Secondary_HealthRegeneration;
	FGameplayTag Attributes_Secondary_ManaRegeneration;
	FGameplayTag Attributes_Secondary_MaxHealth;
	FGameplayTag Attributes_Secondary_MaxMana;
	
	/*Input Tags*/
	FGameplayTag InputTag_LMB;
	FGameplayTag InputTag_RMB;
	FGameplayTag InputTag_1;
	FGameplayTag InputTag_2;
	FGameplayTag InputTag_3;
	FGameplayTag InputTag_4;
	FGameplayTag InputTag_Passive_1;
	FGameplayTag InputTag_Passive_2;
	
	/*DamageTypes*/
	FGameplayTag Damage_Fire;
	FGameplayTag Damage_Arcane;
	FGameplayTag Damage_Lightning;
	FGameplayTag Damage_Physical;
	
	/*Resistances (Extend to SecondaryAttributes)*/
	FGameplayTag Attributes_Secondary_FireResistance;
	FGameplayTag Attributes_Secondary_ArcaneResistance;
	FGameplayTag Attributes_Secondary_LightningResistance;
	FGameplayTag Attributes_Secondary_PhysicalResistance;
	
	/*Debuffs Types*/
	FGameplayTag Debuff_Burn;
	FGameplayTag Debuff_Stun;
	FGameplayTag Debuff_Arcane;
	FGameplayTag Debuff_Physical;
	
	/*Debuffs Magnitudes*/
	FGameplayTag Debuff_Chance;
	FGameplayTag Debuff_Damage;
	FGameplayTag Debuff_Duration;
	FGameplayTag Debuff_Frequency;
	
	/*Meta-Attributes*/
	FGameplayTag Attributes_Meta_IncomingXP;
	
	/*Tags for Abilities*/
	FGameplayTag HitReact;
	
	/*Abilities*/
	FGameplayTag Abilities_Attack;
	FGameplayTag Abilities_Summon;
	FGameplayTag Abilities_None;
	
	FGameplayTag Abilities_Fire_FireBolt;
	FGameplayTag Abilities_Lightning_Electrocute;
	
	/*Passive Spells*/
	FGameplayTag Abilities_Passive_HaloOfProtection;
	FGameplayTag Abilities_Passive_LifeSiphon;
	FGameplayTag Abilities_Passive_ManaSiphon;
	
	FGameplayTag Abilities_HitReact;
	FGameplayTag Abilities_Status_Locked;
	FGameplayTag Abilities_Status_Eligible;
	FGameplayTag Abilities_Status_Unlocked;
	FGameplayTag Abilities_Status_Equipped;
	
	FGameplayTag Abilities_Type_Offensive;
	FGameplayTag Abilities_Type_Passive;
	FGameplayTag Abilities_Type_Neutral;
	
	/*Cooldown*/
	FGameplayTag Cooldown_Fire_FireBolt;
	
	/*Event - Montages*/
	FGameplayTag Montage_Attack_Weapon;
	FGameplayTag Montage_Attack_RightHand;
	FGameplayTag Montage_Attack_LeftHand;
	FGameplayTag Montage_Attack_LeftTail;
	FGameplayTag Montage_Attack_RightTail;
	FGameplayTag Montage_Attack_Summon;
	
	/*CombatSocket*/
	FGameplayTag CombatSocket_Weapon;
	FGameplayTag CombatSocket_RightHand;
	FGameplayTag CombatSocket_LeftHand;
	FGameplayTag CombatSocket_Tail;
	
	/*Player Tags*/
	FGameplayTag Player_Block_CursorTrace;
	FGameplayTag Player_Block_InputHeld;
	FGameplayTag Player_Block_InputPressed;
	FGameplayTag Player_Block_InputReleased;
	
	/*Damage TMaps*/
	TMap<FGameplayTag, FGameplayTag> DamageToResistancesTagsMap;
	TMap<FGameplayTag, FGameplayTag> DamageToDebuffTagsMap;
	
private:
	static FAura_GameplayTags GameplayTags;
};
