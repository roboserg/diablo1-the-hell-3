#include "stdafx.h"

template<typename... T> __forceinline int I( const char* s, T... a ) { return sprintf_s( InfoPanelBuffer, sizeof(InfoPanelBuffer), s, a ... ); }
template<typename... T> __forceinline int I( int l, T... a ) { return sprintf_s( InfoPanelBuffer + l, sizeof(InfoPanelBuffer) - l, a ... ); }
char* par( int v1, int v2 ){ static char buf[64]; if( v2 && v1 != v2 ){ sprintf( buf, "%c(%i-%i)", v1 < 0 ? '-' : '+', abs(v1), abs(v2) ); }else{ sprintf( buf, "%+i", v1 ); } return buf; }
#define F [](Item& i, Effect& e, Player& p)
#define FOR(count) int b = 0, l = 0; for(; b < count; ++b) if(e.type & B(b))

const AffixEffect AffixEffects[255] = { // Item.PrefixEffect и Item.PostfixEffect - uchar - максимум 254 эффекта
	{	AE_TO_HIT,	                       F{ I( "accuracy: %+i", e.chance ); }	},
	{	AE_PERCENT_DAMAGE,	               F{ I( "%+i%% weapon damage", e.minVal ); }	},
	{	AE_TO_HIT_DAMAGE,	               F{ I( "%+i accuracy, %+i%% weapon damage", e.chance, e.minVal ); }	},
	{	AE_PERCENT_AC,	                   F{ I( "%+i%% to armor", e.minVal ); }	},
	{	AE_SPECIAL_AC,	                   F{ I( "armor class: %i", e.minVal ); }	},
	{	AE_AC,	                           F{ I( "%+i to armor", e.minVal ); }	},
	{	AE_RESIST_FIRE,	                   F{ I( " %+i to fire resistance", e.minVal ); }	},
	{	AE_RESIST_LIGHTNING,	           F{ I( "%+i to lightning resistance", e.minVal ); }	},
	{	AE_RESIST_ARCAN,	               F{ I( "%+i to magic resistance", e.minVal ); }	},
	{	AE_RESIST_All,	                   F{ I( "%+i to all resistance", e.minVal ); }	},
	{	AE_RESIST_FIRE_DISABLED,	       F{ I( e.minVal > 0 ? "Resist Fire : %+i%%" : " ", e.minVal ); }	},
	{	AE_SPELLS_LEVEL,	               F{ I( e.minVal >= 0 ? "spells are increased %i levels" : "spells are decreased %i levels", abs(e.minVal) ); }	},
	{	AE_EXTRA_CHARGES,	               F{ I( "Extra charges" ); }	},
	{	AE_SPELL,	                       F{ I( "%i / %i %s charges", i.CurCharges, i.BaseCharges, getSpellName( i.SpellIndex ) ); }	}, // minVal: spell #, # amount of charges
	{	AE_FIRE_HIT_DAMAGE,	               F{ I( "%s Fire melee damage", par(e.minVal, e.maxVal) ); }	},
	{	AE_LIGHTNING_HIT_DAMAGE,	       F{ I( "%s Lightning melee damage", par(e.minVal, e.maxVal) ); }	},
	{	AE_STR,	                           F{ I( "%+i to strength", e.minVal ); }	},
	{	AE_MAG,	                           F{ I( "%+i to magic", e.minVal ); }	},
	{	AE_DEX,	                           F{ I( "%+i to dexterity", e.minVal ); }	},
	{	AE_VIT,	                           F{ I( "%+i to vitality", e.minVal ); }	},
	{	AE_ALL_STAT,	                   F{ I( "%+i to all attributes", e.minVal ); }	},
	{	AE_DFE,	                           F{ I( "%+i damage from enemies", e.minVal ); }	},
	{	AE_HIT_POINTS,	                   F{ I( "%+i to hit points", e.minVal ); }	},
	{	AE_MANA,	                       F{ I( "%+i to mana", e.minVal ); }	},
	{	AE_HIGH_DURABILITY,	               F{ I( "high durability" ); }	},
	{	AE_DECREASED_DURABILITY,	       F{ I( "decreased durability" ); }	},
	{	AE_INDESTRUCTIBLE_DIS,	           F{ I( "indestructible" ); }	},
	{	AE_PLUS_LIGHT_RADIUS,	           F{ I( "+%i%% light radius", 10 * e.minVal ); }	},
	{	AE_MINUS_LIGHT_RADIUS,	           F{ I( "-%i%% light radius", 10 * e.minVal ); }	},
	{	AE_MULTIPLE_ARROWS,	               F{ I( "multishot" ); }	},
	{	AE_FIRE_ARROW_DAMAGE,	           F{ I( "%s fire missile damage", par(e.minVal, e.maxVal) ); }	},
	{	AE_LIGHTNING_ARROW_DAMAGE,	       F{ I( "%s lightning missile damage", par(e.minVal, e.maxVal) ); }	},
	{	AE_FIREBALL_DAMAGE,	               F{ I( "fireball damage: %s", par(e.minVal, e.maxVal) ); }	},
	{	AE_BONUS_DAMAGE_VS_UNDEAD,	       F{ I( "+25%% total melee damage to Undead" ); }	},
	{	AE_LOSE_ALL_REGENERATION,	       F{ I( "lose all regeneration" ); }	},
	{	AE_YOU_CANT_HEAL_DISABLED,	       F{ I( "you can't heal" ); }	},
	{	AE_ARD,	                           F{ I( "absorbs 33%% ranged damage" ); }	},
	{	AE_KNOCKS_TARGET_BACK,	           F{ I( "knocks target back" ); }	},
	{	AE_DAMAGE_VS_DEMONS,	           F{ I( "+25%% total melee damage to Demons" ); }	},
	{	AE_LOSE_ALL_RESISTANCES,	       F{ I( "lose all resistances" ); }	},
	{   AE_2X_FURY_DURATION,               F{ I((p.ClassID == PC_2_MAGE ? "+%i seconds to duration of Concentration" : (p.fullClassId == PFC_KENSEI && MaxCountOfPlayersInGame == 1) ? "+%i seconds to duration of Battle Trance" : "+%i seconds to Fury duration"), p.CharLevel / 6 + 10); }    }, // TODO: remove all player dependency from item generation data
	{	AE_MANA_STEAL_1_2,	               F{ I( i.affixFlag & AF_15_BIG_MANA_STEAL ? "melee hits leech 2%% mana" : "melee hits leech 1%% mana" ); }	},
	{	AE_LIFE_STEAL_1_2,	               F{ I( i.affixFlag & AF_17_BIG_LIFE_STEAL  ? "melee hits leech 2%% life" : "melee hits leech 1%% life" ); }	},
	{	AE_ARMOR_PIERCING,	               F{ I( "armor piercing: %+i%%", (e.minVal*100)/16 ); }	},
	{	AE_FAST_ATTACK_SPEED,	           F{ I( by( MostBit( (i.affixFlag & AF_ATTACK_SPEEDS) >> 17 ), "quick attack", "fast attack", "faster attack", "fastest attack") ); }	},
	{	AE_FAST_HIT_RECOVERY,	           F{ I( by( MostBit( (i.affixFlag & AF_HIT_SPEEDS) >> 21 ), "fast hit recovery", "faster hit recovery", "fastest hit recovery") ); }	},
	{	AE_FAST_BLOCK,	                   F{ I( "fast blocking speed" ); }	},
	{	AE_DAMAGE,	                       F{ I( "adds %i physical damage", e.minVal ); }	},
	{	AE_RANDOM_SPEED_ARROWS,	           F{ I( "fires random speed arrows" ); }	},
	{   AE_UNUSUAL_ITEM_DAMAGE,            F{ I("unusual base damage: %s", par(i.MinDamage, i.MaxDamage)); }	},
	{	AE_UNUSUAL_DURABILITY,	           F{ I( "unusual durability" ); }	},
	{	AE_FASTER_ATTACK_SWING_DISABLED,   F{ I( "Faster attack swing" ); }	},
	{	AE_ONE_HANDED_STAFF,	           F{ I( "one handed item" ); }	},
	{	AE_LIFE_REGEN_PERCENT_100,	       F{ I( "doubles basic life regeneration" ); }	},
	{	AE_LIFE_STEALING_1_2_RND,	       F{ I( "Randomly increased life stealing" ); }	},
	{	AE_NO_STR_REQ,	                   F{ I( "no strength requirement" ); }	},
	{	AE_INFRAVISION,	                   F{ I( "enhanced perception" ); }	},
	{	AE_UNIQUE_GRAPHIC,	0	},
	{	AE_LIGHTNING_DAMAGE,	           F{ I( "lightning damage: %s", par(e.minVal, e.maxVal) ); }	},
	{	AE_CHARGED_BOLTS_ON_HITS_DISABLED, F{ I( "charged bolts on hits" ); }	},
	{	AE_CHANCE_OF_DOUBLE_DAMAGE,	       F{ I( "30%% chance of dealing +50%% damage" ); }	},
	{	AE_DECAYING_DAMAGE_DISABLED,	   F{ I( "decaying %+i%% damage", e.minVal ); }	},
	{	AE_INCREASED_MANA_REGENERATION,	   F{ I( "doubles basic mana regeneration" ); }	},
	{	AE_RANDOM_0_300_PERCENT_DAMAGE,	   F{ I( "Randomized damage: 80-150%%" ); }	},
	{	AE_LOW_DUR_ADD_DAMAGE,	           F{ I( "low dur, %+i%% damage", 2 * e.minVal + 140 ); }	},
	{	AE_LESS_25_MANACOST,	           F{ I( "-25%% mana cost" ); }	},
	{	AE_AC_VS_DEMONS,	               F{ I( "+20 armor against demons" ); }	},
	{	AE_AC_VS_UNDEAD,	               F{ I( "+15 armor against undead" ); }	},
	{	AE_MANA_MOVED_TO_HEALTH,	       F{ I( "50%% Mana moved to Health" ); }	},
	{	AE_HEALTH_MOVED_TO_MANA,	       F{ I( "40%% Health moved to Mana" ); }	},

	{	AE_GOLD_FIND,	                   F{ I( "%+i%% to Gold Found", e.minVal ); }	},
	{	AE_GOLD_ABS_FIND,	               F{ I( "%s to Gold Found", par(e.minVal, e.maxVal) ); }	},
	{	AE_MAGIC_FIND,	                   F{ I( "%+i%% chance of finding magic items", e.minVal ); }	},
	{	AE_SPELL_LEVEL,	                   F{ FOR(PS_COUNT) l += I( l, "%s: %+i spell levels", getSpellName( b ), e.minVal ); }	},
	{	AE_SPELL_PERCENT,	               F{ FOR(PS_COUNT) l += I( l, "%s spell damage: %+i%%", getSpellName( b ), e.minVal ); }	},
	{	AE_SPELL_DAMAGE,	               F{ FOR(PS_COUNT) if (!(e.minVal && e.maxVal)) l += I(l, "%s spell: %+i accuracy", getSpellName(b), e.chance); else l += I(l, e.chance ? "%s to %s spell damage, %+i accuracy" : "%s to %s spell damage", par(e.minVal, e.maxVal), getSpellName(b), e.chance); }	},
	{	AE_ELEMENT_PERCENT,	               F{ FOR(ET_COUNT) l += I( l, "%s element: %+i%% damage", Elements[b], e.minVal); }	},
	{	AE_ELEMENT_DAMAGE,	               F{ FOR(ET_COUNT) if( !(e.minVal && e.maxVal) ) l += I( l, "%s element: %+i accuracy", Elements[b], e.chance ); else l += I( l, e.chance ? "%s to damage of %s elements, %+i accuracy" : "%s to damage of %s elements", par(e.minVal, e.maxVal), Elements[b], e.chance ); }	},
	{	AE_ACTION,	                       F{ I( e.chance < 100 ? "%s %s, chance: %i%%" : "%s %s", BaseActions[e.type].name, par(e.minVal, e.maxVal), e.chance ); }	},
	{	AE_ACTION_PERCENT,	               F{ I( e.chance ? "%s %+i%%, %+i accuracy" : "%s %+i%%", BaseActions[e.type].name, e.minVal, e.chance ); }	},
	{	AE_ACTION_VALUE,	               F{ I( e.chance ? "%s %s, %+i accuracy" : "%s %s", BaseActions[e.type].name, par(e.minVal, e.maxVal), e.chance ); }	},
	{	AE_ARCAN_ARROW_DAMAGE,	           F{ I( "%s arcane missile damage", par(e.minVal, e.maxVal) ); } },
	{	AE_HOLY_ARROW_DAMAGE,	           F{ I( "%s holy missile damage", par(e.minVal, e.maxVal) ); } },
	{	AE_ACID_ARROW_DAMAGE,	           F{ I( "%s acid missile damage", par(e.minVal, e.maxVal) ); } },
	{	AE_FAST_CAST,	                   F{ I( by( MostBit( (i.affixFlag2 & AF_CAST_SPEEDS) >> 7 ), "fast casting speed", "faster casting speed", "fastest casting speed" ) ); }	},
	{	AE_STATS_PERCENT,	               F{ I( "%+i%% to all attributes", e.minVal ); }	},
	{	AE_STR_PERCENT,	                   F{ I( "%+i%% to strength", e.minVal ); }	},
	{	AE_DEX_PERCENT,	                   F{ I( "%+i%% to dexterity", e.minVal ); }	},
	{	AE_MAG_PERCENT,	                   F{ I( "%+i%% to magic", e.minVal ); }	},
	{	AE_VIT_PERCENT,	                   F{ I( "%+i%% to vitality", e.minVal ); }	},
	{	AE_LIFE_REGEN,	                   F{ I( "%+i to life regeneration", e.minVal ); }	},
	{	AE_MANA_REGEN,	                   F{ I( "%+i to mana regeneration", e.minVal ); }	},
	{	AE_LIFE_REGEN_PERCENT,	           F{ I( "%+i%% to life regeneration", e.minVal ); }	},
	{	AE_MANA_REGEN_PERCENT,	           F{ I( "%+i%% to mana regeneration", e.minVal ); }	},
	{	AE_XP_GAIN,	                       F{ I( "%s to experience gained", par(e.minVal, e.maxVal) ); }	},
	{	AE_XP_GAIN_PERCENT,	               F{ I( "%+i%% to experience gained", e.minVal ); }	},
	{	AE_ABSORB_MELEE_DAMAGE,	           F{ I( "%+i to melee damage resistance", e.minVal ); }	},
	{	AE_ABSORB_RANGED_DAMAGE,	       F{ I( "%+i to arrow damage resistance", e.minVal ); }	},
	{	AE_SUMMON_HP_PERCENT,	           F{ I( "%+i%% to health of summoned minions", e.minVal ); }	},
	{	AE_SUMMON_DAMAGE_PERCENT,	       F{ I( "%+i%% to damage of summoned minions", e.minVal ); }	},
	{	AE_SUMMON_AC_PERCENT,	           F{ I( "%+i%% to armor of summoned minions", e.minVal ); }	},
	{	AE_SUMMON_TO_HIT,	               F{ I( "%+i to accuracy of summoned minions", e.chance ); }	},
	{	AE_SUMMON_HP,	                   F{ I( "%+i to health of summoned minions", e.minVal ); }	},
	{	AE_SUMMON_DAMAGE,	               F{ I( "%s to damage of summoned minions", par(e.minVal, e.maxVal) ); }	},
	{	AE_SUMMON_AC,	                   F{ I( "%+i to armor of summoned minions", e.minVal ); }	},
	{	AE_BLOCK_CHANCE,	               F{ I( "%+i to block rating", e.chance ); }	},
	{	AE_CRIT_CHANCE,	                   F{ I( "%+i%% crit chance", e.chance ); }	},
	{	AE_CRIT_DAMAGE_PERCENT,	           F{ I( "%+i%% crit damage", e.minVal ); }	},
	{	AE_CRIT_PERCENT,	               F{ I( "%+i%% to crit damage, %+i%% crit chance", e.minVal, e.chance ); }	},
	{	AE_CRIT_DAMAGE,	                   F{ I( "%s to crit damage", par(e.minVal, e.maxVal) ); }	},
	{	AE_SPICIES_DAMAGE,	               F{ FOR(MON_count) l += I( l, "%s damage to %s", par(e.minVal, e.maxVal), Spicies[b] ); }	},
	{	AE_SPICIES_DAMAGE_PERCENT,	       F{ FOR(MON_count) l += I( l, "%+i%% weapon damage to %s", e.minVal, Spicies[b] ); }	},
	{	AE_SPICIES_TO_HIT,	               F{ FOR(MON_count) l += I( l, "%+i accuracy against %s", e.chance, Spicies[b] ); }	},
	{	AE_SPICIES_AC,	                   F{ FOR(MON_count) l += I( l, "%+i armor against %s", e.minVal, Spicies[b] ); }	},
	{	AE_SPICIES_AC_PERCENT,	           F{ FOR(MON_count) l += I( l, "%+i%% armor against %s", e.minVal, Spicies[b] ); }	},
	{	AE_SPICIES_DFE,	                   F{ FOR(MON_count) l += I( l, "%+i damage taken from %s", e.minVal, Spicies[b] ); }	},
	{	AE_LIFE_PERCENT,	               F{ I( "hit points: %+i%%", e.minVal ); }	},
	{	AE_MANA_PERCENT,	               F{ I( "mana: %+i%%", e.minVal ); }	},
	{	AE_WEAPON_PERCENT,	               F{ FOR(W_COUNT) l += I( l, "%+i%% to %s dmg ", e.minVal, Weapons[b] ); }	},
	{	AE_RESIST,	                       F{ I( "%+i to %s resistance", i.resist[(uchar)e.type], Elements[(uchar)e.type]  ); }	},
	{	AE_ATTACK_SPEED,	               F{ I( "%+i%% attack speed", e.minVal ); }	},
	{	AE_CAST_SPEED,	                   F{ I( "%+i%% cast speed", e.minVal ); }	},
	{	AE_THORNS_PERCENT,	               F{ I( "%+i%% thorns damage", e.minVal ); }	},
	{	AE_STUN_RESIST,                    F{ I( "%+i to stun threshold", e.minVal ); } },
	{	AE_ARCANE_HIT_DAMAGE,	           F{ I("%s arcane melee damage", par(e.minVal, e.maxVal) ); } },
	{	AE_HOLY_HIT_DAMAGE,	               F{ I("%s holy melee damage", par(e.minVal, e.maxVal) ); } },
	{	AE_ACID_HIT_DAMAGE,	               F{ I("%s acid melee damage", par(e.minVal, e.maxVal) ); } },
	{	AE_REQUIRED_CLVL,                  F{ I( "requires character level %i", e.minVal ); }	},
	{	AE_COLD_HIT_DAMAGE,	               F{ I("%s cold melee damage", par(e.minVal, e.maxVal) ); } },
	{	AE_COLD_ARROW_DAMAGE,	           F{ I("%s cold missile damage", par(e.minVal, e.maxVal) ); } },
	{	AE_BONUS_DAMAGE_VS_BEASTS,	       F{ I("+25%% total melee damage to Beasts"); } },
	{	AE_SOCKET,	0	},

	{	AE_CLVL_AC,	                       F{ int l = 0;    l += I(l,"AC: ");                                        l += I(l,"%+i (",   e.minVal + p.CharLevel * e.maxVal / 100); if( e.minVal ) l += I(l,"%i + ", e.minVal); I(l,"CLVL x %g)", double(e.maxVal)/100); } },
	{	AE_CLVL_HIT,	                   F{ int l = 0;    l += I(l,"Accuracy: ");                                  l += I(l,"%+i (",   e.minVal + p.CharLevel * e.maxVal / 100); if( e.minVal ) l += I(l,"%i + ", e.minVal); I(l,"CLVL x %g)", double(e.maxVal)/100); } },
	{	AE_CLVL_DAMAGE,	                   F{ int l = 0;    l += I(l,"Damage: ");                                    l += I(l,"%+i (",   e.minVal + p.CharLevel * e.maxVal / 100); if( e.minVal ) l += I(l,"%i + ", e.minVal); I(l,"CLVL x %g)", double(e.maxVal)/100); } },
	{	AE_CLVL_DAMAGE_PERCENT,	           F{ int l = 0;    l += I(l,"Weapon Damage: ");                             l += I(l,"%+i%% (", e.minVal + p.CharLevel * e.maxVal / 100); if( e.minVal ) l += I(l,"%i + ", e.minVal); I(l,"CLVL x %g)", double(e.maxVal)/100); } },
	{	AE_CLVL_DFE,	                   F{ int l = 0;    l += I(l,"DFE: ");                                       l += I(l,"%+i (",   e.minVal + p.CharLevel * e.maxVal / 100); if( e.minVal ) l += I(l,"%i + ", e.minVal); I(l,"CLVL x %g)", double(e.maxVal)/100); } },
	{	AE_CLVL_RESIST_ALL,	               F{ int l = 0;    l += I(l,"Resist all: ");                                l += I(l,"%+i (",   e.minVal + p.CharLevel * e.maxVal / 100); if( e.minVal ) l += I(l,"%i + ", e.minVal); I(l,"CLVL x %g)", double(e.maxVal)/100); } },
	{	AE_CLVL_STAT_ALL,	               F{ int l = 0;    l += I(l,"All Attributes: ");                            l += I(l,"%+i (",   e.minVal + p.CharLevel * e.maxVal / 100); if( e.minVal ) l += I(l,"%i + ", e.minVal); I(l,"CLVL x %g)", double(e.maxVal)/100); } },
	{	AE_CLVL_HP,	                       F{ int l = 0;    l += I(l,"Life: ");                                      l += I(l,"%+i (",   e.minVal + p.CharLevel * e.maxVal / 100); if( e.minVal ) l += I(l,"%i + ", e.minVal); I(l,"CLVL x %g)", double(e.maxVal)/100); } },
	{	AE_CLVL_MANA,	                   F{ int l = 0;    l += I(l,"Mana: ");                                      l += I(l,"%+i (",   e.minVal + p.CharLevel * e.maxVal / 100); if( e.minVal ) l += I(l,"%i + ", e.minVal); I(l,"CLVL x %g)", double(e.maxVal)/100); } },
	{	AE_CLVL_MELEE_RES,	               F{ int l = 0;    l += I(l,"Resist Melee damage: ");                       l += I(l,"%+i (",   e.minVal + p.CharLevel * e.maxVal / 100); if( e.minVal ) l += I(l,"%i + ", e.minVal); I(l,"CLVL x %g)", double(e.maxVal)/100); } },
	{	AE_CLVL_ARROW_RES,	               F{ int l = 0;    l += I(l,"Resist Arrow damage: ");                       l += I(l,"%+i (",   e.minVal + p.CharLevel * e.maxVal / 100); if( e.minVal ) l += I(l,"%i + ", e.minVal); I(l,"CLVL x %g)", double(e.maxVal)/100); } },
	{	AE_CLVL_STUN_RES,	               F{ int l = 0;    l += I(l,"Stun threshold: ");                            l += I(l,"%+i (",   e.minVal + p.CharLevel * e.maxVal / 100); if( e.minVal ) l += I(l,"%i + ", e.minVal); I(l,"CLVL x %g)", double(e.maxVal)/100); } },
	{	AE_CLVL_GOLD,	                   F{ int l = 0;    l += I(l,"Gold found: ");                                l += I(l,"%+i%% (", e.minVal + p.CharLevel * e.maxVal / 100); if( e.minVal ) l += I(l,"%i + ", e.minVal); I(l,"CLVL x %g)", double(e.maxVal)/100); } },
	{	AE_CLVL_XP,	                       F{ int l = 0;    l += I(l,"Experience gained: ");                         l += I(l,"%+i%% (", e.minVal + p.CharLevel * e.maxVal / 100); if( e.minVal ) l += I(l,"%i + ", e.minVal); I(l,"CLVL x %g)", double(e.maxVal)/100); } },
	{	AE_CLVL_SPELL_ALL,	               F{ int l = 0;    l += I(l,"Spell power: ");                               l += I(l,"%+i%% (", e.minVal + p.CharLevel * e.maxVal / 100); if( e.minVal ) l += I(l,"%i + ", e.minVal); I(l,"CLVL x %g)", double(e.maxVal)/100); } },
	{	AE_CLVL_RESIST,	                   F{ FOR(ET_COUNT) l += I(l,"%s ", Elements[b]);     l += I(l, "Resist: "); l += I(l,"%+i (",   e.minVal + p.CharLevel * e.maxVal / 100); if( e.minVal ) l += I(l,"%i + ", e.minVal); I(l,"CLVL x %g)", double(e.maxVal)/100); } },
	{	AE_CLVL_STAT,	                   F{ FOR(ST_count) l += I(l," %s", Stats[b]);        l += I(l, ": ");       l += I(l,"%+i (",   e.minVal + p.CharLevel * e.maxVal / 100); if( e.minVal ) l += I(l,"%i + ", e.minVal); I(l,"CLVL x %g)", double(e.maxVal)/100); } },
	{	AE_CLVL_SPELL_LVL,	               F{ FOR(PS_COUNT) l += I(l,"%s ", getSpellName(b)); l += I(l, "level: ");  l += I(l,"%+i (",   e.minVal + p.CharLevel * e.maxVal / 100); if( e.minVal ) l += I(l,"%i + ", e.minVal); I(l,"CLVL x %g)", double(e.maxVal)/100); } },
	{	AE_CLVL_ELEM_PERCENT,	           F{ FOR(ET_COUNT) l += I(l,"%s ", Elements[b]);     l += I(l, "Damage: "); l += I(l,"%+i%% (", e.minVal + p.CharLevel * e.maxVal / 100); if( e.minVal ) l += I(l,"%i + ", e.minVal); I(l,"CLVL x %g)", double(e.maxVal)/100); } },
	{	AE_CLVL_SPELL_PERCENT,	           F{ FOR(PS_COUNT) l += I(l,"%s ", getSpellName(b)); l += I(l, "damage: "); l += I(l,"%+i%% (", e.minVal + p.CharLevel * e.maxVal / 100); if( e.minVal ) l += I(l,"%i + ", e.minVal); I(l,"CLVL x %g)", double(e.maxVal)/100); } },
	{	AE_CLVL_CRIT_CHANCE,               F{ int l = 0;    l += I(l,"Crit chance: ");                               l += I(l,"%+i%% (", e.minVal + p.CharLevel * e.maxVal / 100); if( e.minVal ) l += I(l,"%i + ", e.minVal); I(l,"CLVL x %g)", double(e.maxVal)/100); } },
	{	AE_CLVL_CRIT_DAMAGE_PERCENT,	   F{ int l = 0;    l += I(l,"Crit damage: ");                               l += I(l,"%+i%% (", e.minVal + p.CharLevel * e.maxVal / 100); if( e.minVal ) l += I(l,"%i + ", e.minVal); I(l,"CLVL x %g)", double(e.maxVal)/100); } },
	{	AE_CLVL_SUMMON_DAMAGE,			   F{ int l = 0;    l += I(l,"Minion damage: ");                             l += I(l,"%+i (",   e.minVal + p.CharLevel * e.maxVal / 100); if( e.minVal ) l += I(l,"%i + ", e.minVal); I(l,"CLVL x %g)", double(e.maxVal)/100); } },
	{	AE_CLVL_SUMMON_DAMAGE_PERCENT,	   F{ int l = 0;    l += I(l,"Minion damage: ");                             l += I(l,"%+i%% (", e.minVal + p.CharLevel * e.maxVal / 100); if( e.minVal ) l += I(l,"%i + ", e.minVal); I(l,"CLVL x %g)", double(e.maxVal)/100); } },
	{	AE_CLVL_SUMMON_TO_HIT,			   F{ int l = 0;    l += I(l,"Minion Accuracy: ");                           l += I(l,"%+i (",   e.minVal + p.CharLevel * e.maxVal / 100); if( e.minVal ) l += I(l,"%i + ", e.minVal); I(l,"CLVL x %g)", double(e.maxVal)/100); } },
	{	AE_CLVL_SUMMON_AC,				   F{ int l = 0;    l += I(l,"Minion AC: ");                                 l += I(l,"%+i (",   e.minVal + p.CharLevel * e.maxVal / 100); if( e.minVal ) l += I(l,"%i + ", e.minVal); I(l,"CLVL x %g)", double(e.maxVal)/100); } },
	{	AE_CLVL_SUMMON_HP,				   F{ int l = 0;    l += I(l,"Minion Health: ");                             l += I(l,"%+i (",   e.minVal + p.CharLevel * e.maxVal / 100); if( e.minVal ) l += I(l,"%i + ", e.minVal); I(l,"CLVL x %g)", double(e.maxVal)/100); } },
	{	AE_CLVL_SUMMON_HP_PERCENT,		   F{ int l = 0;    l += I(l,"Minion Health: ");                             l += I(l,"%+i%% (", e.minVal + p.CharLevel * e.maxVal / 100); if( e.minVal ) l += I(l,"%i + ", e.minVal); I(l,"CLVL x %g)", double(e.maxVal)/100); } },
	{	AE_NO	}
};

int	ActThorns( uint playerIndex, int type, int minVal, int maxVal, int row, int col );
int ApplyWineFromTearsPerk(uint playerIndex, int type, int minVal, int maxVal, int row, int col);


BaseAction BaseActions[] = {
	{ EA_NO,                    "Do nothing",					T_NO,          0 },
	{ EA_FIRE_HIT,              "Fire hit",						T_ATTACK,      0 },
	{ EA_LIGHTNING_HIT,         "Lightning hit",				T_ATTACK,      0 },
	{ EA_FIRE_ARROW,            "Fire arrow damage",			T_ATTACK,      0 },
	{ EA_LIGHTNING_ARROW,       "Lightning arrow",				T_ATTACK,      0 },
	{ EA_KNOCK_BACK,            "Knock target back",			T_HIT,         0 },
	{ EA_LIFE_STEAL,            "Life leech on melee hit:",		T_DAMAGE,      0 },
	{ EA_MANA_STEAL,            "Mana leech on melee hit:",		T_DAMAGE,      0 },
	{ EA_TAKEN_TO_MANA,         "Damage taken to mana",			T_TAKE_DAMAGE, 0 },
	{ EA_THORNS,                "Thorns damage",				T_TAKE_MELEE,  ActThorns },
	{ EA_WINE_FROM_TEARS,       "Wine heal",					T_TAKE_HIT,    ApplyWineFromTearsPerk },
	{ EA_ARCAN_ARROW,           "Arcane arrow",					T_ATTACK,      0 },
	{ EA_HOLY_ARROW,            "Holy arrow",					T_ATTACK,      0 },
	{ EA_ACID_ARROW,            "Acid arrow",					T_ATTACK,      0 },
	{ EA_ARCANE_HIT,            "Arcane hit",					T_ATTACK,      0 },
	{ EA_HOLY_HIT,              "Holy hit",						T_ATTACK,      0 },
	{ EA_ACID_HIT,              "Acid hit",						T_ATTACK,      0 },
	{ EA_COLD_HIT,              "Cold hit",						T_ATTACK,      0 },
	{ EA_COLD_ARROW,            "Cold arrow",					T_ATTACK,      0 },

	{ EA_QUENCH_DAMAGE,         "Damage",						T_DAMAGE,      0 },
	{ EA_QUENCH_ARMOR,          "Armor",						T_DAMAGE,      0 },
	{ EA_QUENCH_SPELL_DAMAGE,   "Spell damage",					T_DAMAGE,      0 },
	{ EA_QUENCH_SUMMON_DAMAGE,  "Summon damage",				T_DAMAGE,      0 },

	//{	EA_THORNS_FIRE,	"Thorns",	T_TAKE_MELEE,	0	}, 	// тут можно будет добавить это:
	// X-Y magic hit damage / magic arrows (трн перекрас огнеэфекта на бордовый), пудель сделал стрелы, мили еще надо добавить
	// X-Y holy hit damage / holy arrows (TRN перекрас на светло белый), пудель сделал стрелы, мили еще надо добавить
	// X-Y acid hit damage / acid arrows (TRN перекрас на bright-yellow), пудель сделал стрелы, мили еще надо добавить
	// X-Y cold hit damage / cold arrows (TRN перекрас на светло-серый/почти-белый??), нет ни стрели ни мили.

	{	EA_END_MARKER }
};

//----- (th2) -------------------------------------------------------------
void __fastcall ActGoldFind( int& gold )
{
    const Player& player = Players[CurrentPlayerIndex];
    int newGoldValue = gold
        + gold * player.goldFind / 100
        + RngFromRange( player.goldAbsFindMin, player.goldAbsFindMax );
    LimitToMin(newGoldValue, 1);
	gold = newGoldValue;
}
	
BaseCrit BaseCrits[CR_COUNT][PFC_COUNT] = {
	// base_chance,	+%damage,	+damageMin,	+damageMax,	CLVL_Div,	func?
	{ // melee
	{  5, 200, 0, 0, 0, 0 }, // WARRIOR, +10% DPS
	{  5, 200, 0, 0, 0, 0 }, // INQUISITOR, +10%
	{ 10, 100, 5, 10, 0, 0 }, // GUARDIAN, +10%
	{  5, 150, 0, 0, 0, 0 }, // TEMPLAR, +7,5%
	{ 0, 0, 0, 0, 0, 0 }, // ARCHER
	{ 0, 0, 0, 0, 0, 0 }, // SCOUT
	{ 0, 0, 0, 0, 0, 0 }, // SHARPSHOOTER
	{ 0, 0, 0, 0, 0, 0 }, // TRAPPER
	{ 0, 0, 0, 0, 0, 0 }, // MAGE
	{ 0, 0, 0, 0, 0, 0 }, // ELEMENTALIST
	{ 0, 0, 0, 0, 0, 0 }, // DEMONOLOGIST?
	{ 0, 0, 0, 0, 0, 0 }, // NECROMANCER?
	{ 0, 0, 0, 0, 0, 0 }, // BEASTMASTER?
	{ 0, 0, 0, 0, 0, 0 }, // WARLOCK?
	{ 10, 200, 0, 0, 0, 0 }, // MONK, +20%
	{  8, 125, 0, 0, 0, 0 }, // KENSEI, +10%
	{  6, 100, 0, 0, 0, 0 }, // SHUGOKI, +6%
	{  8, 150, 0, 0, 0, 0 }, // SHINOBI, +12%
	{  7, 100, 3, 5, 0, 0 }, // ROGUE, +7%
	{ 12, 250, 10, 15, 0, 0 }, // ASSASSIN, +30%
	{  8, 125, 0, 0, 0, 0 }, // IRON MAIDEN, +10%
	{ 0, 0, 0, 0, 0, 0 }, // BOMBARDIER
	{ 0, 0, 0, 0, 0, 0 }, // SAVAGE, NO CRITS
	{  6, 150, 0, 0, 0, 0 }, // BERSERKER, +9%
	{  5, 200, 0, 0, 0, 0 }, // EXECUTIONER, +10%
	{  5, 150, 0, 0, 0, 0 }, // THRAEX, +7.5%
	{  3, 130, 10, 20, 0, 0 }, // MURMILLO, +4%
	{  3, 100, 0, 0, 0, 0 }, // DIMACHAERUS, +3%
	{ 11, 100, 1, 2, 0, 0 }, // SECUTOR, +11%
	},
	{ // arrow
	{ 8, 45, 0, 0, 0, 0 }, // WARRIOR, +3,6% 
	{ 3, 40, 0, 0, 0, 0 }, // INQUISITOR, +1,2% 
	{ 7, 90, 10, 20, 0, 0 }, // GUARDIAN, +6,3%
	{ 9, 60, 0, 0, 0, 0 }, // TEMPLAR, +5,4%
	{ 10, 140, 0, 0, 0, 0 }, // ARCHER, +14%
	{ 0, 0, 0, 0, 0, 0 }, // SCOUT
	{ 12, 160, 10, 20, 0, 0 }, // SHARPSHOOTER, +19,2%
	{ 8, 80, 0, 0, 0, 0 }, // TRAPPER, +6,4%
	{ 0, 0, 0, 0, 0, 0 }, // MAGE
	{ 0, 0, 0, 0, 0, 0 }, // ELM
	{ 0, 0, 0, 0, 0, 0 }, // DMN
	{ 0, 0, 0, 0, 0, 0 }, // NCR
	{ 0, 0, 0, 0, 0, 0 }, // BST
	{ 0, 0, 0, 0, 0, 0 }, // WRLK
	{ 4, 90, 0, 0, 0, 0 }, // MONK, +3,6%
	{ 3, 135, 0, 0, 0, 0 }, // KNS, +3,6%
	{ 6, 60, 0, 0, 0, 0 }, // SHG, +3,6%
	{ 10, 36, 0, 0, 0, 0 }, // SHN, +3,6%
	{ 0, 0, 0, 0, 0, 0 }, // ROGUE, no crits
	{ 7, 250, 7, 9, 0, 0 }, // ASN, +17,5%
	{ 9, 75, 0, 0, 0, 0 }, // IM, +6,75%
	{ 0, 0, 0, 0, 0, 0 }, // BMB 0
	{ 0, 0, 0, 0, 0, 0 }, // SAVAGE 0
	{ 7, 50, 0, 0, 0, 0 }, // BRS, +3,6%
	{ 4, 90, 0, 0, 0, 0 }, // EXE, +3,6%
	{ 5, 72, 0, 0, 0, 0 }, // TRX, +3,6%
	{ 2, 100, 0, 0, 0, 0 }, // MRM, +2%
	{ 8, 45, 0, 0, 0, 0 }, // DMC, +3,6%
	{ 3, 120, 0, 0, 0, 0 }, // SCT, +3,6%
	},
	{ // magic missile
	{ 0, 0, 0, 0, 0, 0 }, // WARRIOR
	{ 1, 10, 0, 0, 85, 0 }, // INQUISITOR
	{ 0, 0, 0, 0, 0, 0 }, // GUARDIAN
	{ 0, 0, 0, 0, 0, 0 }, // TEMPLAR
	{ 0, 0, 0, 0, 0, 0 }, // ARCHER
	{ 1, 50, 0, 0, 30, 0 }, // SCOUT, +3% DPS on clvl 150 (6% for +50% dmg)
	{ 0, 50, 0, 0, 0, 0 }, // SHARPSHOOTER
	{ 0, 50, 0, 0, 0, 0 }, // TRAPPER
	{ 5, 50, 0, 0, 0, 0 }, // MAGE, +2,5% DPS on clvl 150 (5% for +50% dmg)
	{ 5, 60, 0, 0, 0, 0 }, // ELEMENTALIST, +3% DPS on clvl 150 (5% for +60% dmg)
	{ 0, 50, 0, 0, 0, 0 }, // DEMONOLOGIST
	{ 0, 50, 0, 0, 0, 0 }, // NECROMANCER
	{ 0, 50, 0, 0, 0, 0 }, // BEASTMASTER
	{ 5, 40, 0, 0, 0, 0 }, // WARLOCK, +2% DPS on clvl 150 (5% for +40% dmg)
	{ 0, 10, 0, 0, 0, 0 }, // MONK
	{ 0, 10, 0, 0, 0, 0 }, // KENSEI
	{ 0, 10, 0, 0, 0, 0 }, // SHUGOKI
	{ 0, 20, 0, 0, 0, 0 }, // SHINOBI
	{ 5, 75, 0, 0, 14, 0 }, // ROGUE, +11,25% DPS on clvl 150 (15% for +75% dmg)
	{ 0, 50, 0, 0, 14, 0 }, // ASSASSIN, +5% DPS on clvl 150 (10% for +50% dmg)
	{ 0, 30, 0, 0, 0, 0 }, // IRON MAIDEN
	{ 5, 85, 0, 0, 5, 0 }, // BOMBARDIER
	{ 0, 10, 0, 0, 0, 0 }, // SAVAGE
	{ 0, 10, 0, 0, 0, 0 }, // BERSERKER
	{ 0, 10, 0, 0, 0, 0 }, // EXECUTIONER
	{ 0, 10, 0, 0, 0, 0 }, // THRAEX
	{ 0, 10, 0, 0, 0, 0 }, // MURMILLO
	{ 0, 10, 0, 0, 0, 0 }, // DIMACHAERUS
	{ 0, 40, 0, 0, 0, 0 }, // SECUTOR
	},
	{ // reflect
	{ 0, 50, 0, 0, 0, 0 }, // WARRIOR
	{ 0, 50, 0, 0, 0, 0 }, // WARRIOR
	{ 0, 50, 0, 0, 0, 0 }, // WARRIOR
	{ 0, 50, 0, 0, 0, 0 }, // WARRIOR
	{ 0, 50, 0, 0, 0, 0 }, // ARCHER
	{ 0, 50, 0, 0, 0, 0 }, // ARCHER
	{ 0, 50, 0, 0, 0, 0 }, // ARCHER
	{ 0, 50, 0, 0, 0, 0 }, // ARCHER
	{ 0, 50, 0, 0, 0, 0 }, // MAGE
	{ 0, 50, 0, 0, 0, 0 }, // MAGE
	{ 0, 50, 0, 0, 0, 0 }, // MAGE
	{ 0, 50, 0, 0, 0, 0 }, // MAGE
	{ 0, 50, 0, 0, 0, 0 }, // MAGE
	{ 0, 50, 0, 0, 0, 0 }, // MAGE
	{ 0, 150, 0, 0, 0, 0 }, // MONK
	{ 0, 150, 0, 0, 0, 0 }, // MONK
	{ 0, 150, 0, 0, 0, 0 }, // MONK
	{ 0, 150, 0, 0, 0, 0 }, // MONK
	{ 0, 50, 0, 0, 0, 0 }, // ROGUE
	{ 0, 50, 0, 0, 0, 0 }, // ROGUE
	{ 20, 200, 0, 0, 0, 0 }, // im, +40% DPS on clvl 150 (20% for +200% dmg)
	{ 0, 50, 0, 0, 0, 0 }, // ROGUE
	{ 0, 200, 0, 0, 0, 0 }, // SAVAGE
	{ 0, 200, 0, 0, 0, 0 }, // SAVAGE
	{ 0, 200, 0, 0, 0, 0 }, // SAVAGE
	{ 0, 200, 0, 0, 0, 0 }, // SAVAGE
	{ 0, 200, 0, 0, 0, 0 }, // SAVAGE
	{ 0, 200, 0, 0, 0, 0 }, // SAVAGE
	{ 0, 200, 0, 0, 0, 0 }, // SAVAGE
	},
	{ // elemental arrow/weapon explosion
	{ 0, 50, 0, 0, 0, 0 }, // WARRIOR
	{ 10, 100, 0, 0, 29, 0 }, // INQUISITOR, +15% DPS on clvl 150 (15% for +100% dmg)
	{ 0, 50, 0, 0, 0, 0 }, // GUARDIAN
	{ 0, 50, 0, 0, 0, 0 }, // TEMPLAR
	{ 0, 50, 0, 0, 0, 0 }, // ARCHER
	{ 10, 100, 0, 0, 29, 0 }, // SCOUT, +15% DPS on clvl 150 (15% for +100% dmg)
	{ 0, 50, 0, 0, 0, 0 }, // SHARPSHOOTER
	{ 0, 50, 0, 0, 0, 0 }, // TRAPPER
	{ 0, 50, 0, 0, 0, 0 }, // MAGE, 
	{ 0, 50, 0, 0, 0, 0 }, // ELEMENTALIST,
	{ 0, 50, 0, 0, 0, 0 }, // DEMONOLOGIST
	{ 0, 50, 0, 0, 0, 0 }, // NECROMANCER
	{ 0, 50, 0, 0, 0, 0 }, // BEASTMASTER
	{ 0, 50, 0, 0, 0, 0 }, // WARLOCK,
	{ 0, 50, 0, 0, 0, 0 }, // MONK
	{ 0, 50, 0, 0, 0, 0 }, // KENSEI
	{ 0, 50, 0, 0, 0, 0 }, // SHUGOKI
	{ 0, 50, 0, 0, 0, 0 }, // SHINOBI
	{ 5, 30, 0, 0, 29, 0 }, // ROGUE, +3% DPS on clvl 150 (10% for +30% dmg)
	{ 1, 60, 0, 0, 26, 0 }, // ASSASSIN, +3,6% DPS on clvl 150 (6% for +60% dmg)
	{ 0, 50, 0, 0, 0, 0 }, // IRON MAIDEN
	{ 0, 50, 0, 0, 0, 0 }, // BOMBARDIER
	{ 0, 50, 0, 0, 0, 0 }, // SAVAGE
	{ 0, 50, 0, 0, 0, 0 }, // BERSERKER
	{ 0, 50, 0, 0, 0, 0 }, // EXECUTIONER
	{ 0, 50, 0, 0, 0, 0 }, // THRAEX
	{ 0, 50, 0, 0, 0, 0 }, // MURMILLO
	{ 0, 50, 0, 0, 0, 0 }, // DIMACHAERUS
	{ 0, 50, 0, 0, 0, 0 }, // SECUTOR
	},
};


BaseCrit GetBaseCrits(int critType, int playerIndex)
{
	Player& player = Players[playerIndex];
	BaseCrit bc = BaseCrits[critType][player.fullClassId];
	if (critType == CR_ARROW && HasTrait(playerIndex, TraitId::Ranger)) {
		bc.chance += 2 + player.CharLevel / 18;
	}
	else if (critType == CR_MELEE && HasTrait(playerIndex, TraitId::Fechtmeister)) {// else because these traits are incompatible
		bc.chance += 4;
		bc.percent += 50;
	}
	else if (player.fullClassId == PFC_DIMACHAERUS && critType == CR_MELEE && (is(GameMode, GM_IRONMAN, GM_NIGHTMARE, GM_SURVIVAL))) {
		bc.chance += 3;
	}
	//------------------------ trait specials ----------
	if (HasTrait(playerIndex, TraitId::Mamluk)) {
		if (critType == CR_ARROW) {
			bc.chance += 5 + player.CharLevel / 29;
		}
		else if (critType == CR_MELEE) {
			bc.chance += 5 + player.CharLevel / 29;
		}
		else if (critType == CR_MAGIC) {
			bc.chance = 0;
		}
		else if (critType == CR_ELEMENTAL) {
			bc.chance = 10; bc.percent = 200;
		}
	}
	else if (HasTrait(playerIndex, TraitId::Paladin)) {
		if (critType == CR_MAGIC) {
			bc.chance = 5 + player.CharLevel / 10;
			bc.percent = 200;
		}
	}
	else if (HasTrait(playerIndex, TraitId::Pistoleer)) {
		if (critType == CR_MELEE) {
			bc.chance = 0;
			bc.percent = 0;
		}
	}
	return bc;
}

//----- (th2) -------------------------------------------------------------
void __fastcall ActCriticalHit( int& damage, int playerIndex, int row, int col, bool playSound,int damageType, int baseMissileIndex )
{
	Player& player = Players[playerIndex];
	BaseMissile& bm = BaseMissiles[baseMissileIndex];
	int critType = CR_MAGIC;
	if (baseMissileIndex == -1) { 
		critType = CR_MELEE; 
	}
	else if (baseMissileIndex == -2) { 
		critType = CR_REFLECT; 
	}
	else if (bm.EffectType == MT_0_ARROW) {
		if (bm.DamageType == ET_0_PHYSICAL) {
			critType = CR_ARROW;
		}
		else {
			critType = CR_ELEMENTAL;
		}
	}
	BaseCrit bc = GetBaseCrits(critType, playerIndex);

	int chance = bc.chance + (bc.levelDiv ? player.CharLevel / bc.levelDiv : 0);
	int percent = bc.percent;
	int damageMin = bc.damageMin;
	int damageMax = bc.damageMax;

	// Additional crits from items and perks now work only for melee damage and phisical part of arrows
	if (critType == CR_MELEE || (critType == CR_ARROW && damageType == ET_0_PHYSICAL)) {
		chance += player.critChance;
		percent += player.critPercent;
		if (player.fullClassId != PFC_TRAPPER) {
			damageMin += player.critDamageMin;
			damageMax += player.critDamageMax;
		}
	}
	if ((damageMin || damageMax || percent) && chance > 0) {
		if (RNG(100) < chance) {
			if (playSound && damageType == 0) {
				PlayLocalSound(S_972_CRIT_SOUND_01, row, col);
			}
			damage += damage * percent / 100;
			if (damageMax || damageMin) damage += RngFromRange(damageMin, damageMax);
		}
	}
}

//----- (th2) -------------------------------------------------------------
int ApplyWineFromTearsPerk(uint playerIndex, int /*type*/, int minVal, int maxVal, int row, int col) {
	Player& player = Players[playerIndex];
	player.CurLife += minVal << 6;
	player.BaseLife += minVal << 6;
	LimitToMax(player.CurLife, player.MaxCurLife);
	LimitToMax(player.BaseLife, player.MaxBaseLife);
	return 1;
}

//----- (th2) -------------------------------------------------------------
int	ActThorns( uint playerIndex, int /*type*/, int minVal, int maxVal, int row, int col )
{
    int monsterNumber = MonsterMap[ row ][ col ];
    if( monsterNumber ){
        PvM_Melee(playerIndex, abs(monsterNumber) - 1, false, true, minVal, maxVal);
    }
    return 1;
}

//----- (th2) -------------------------------------------------------------
void OnTakeMeleeTrigger( int monsterIndex, int playerIndex )
{
    Player& player = Players[playerIndex];
    for( size_t i = 0; player.effectAction[i].id != EA_NO; ++i ){
        EffectAction& action = player.effectAction[i];
        BaseAction& baseAction = BaseActions[action.id];
        if( (baseAction.trigger & T_TAKE_MELEE) != 0 && baseAction.act != nullptr ){
            int toProcRandFactor = RNG(100);
            if( toProcRandFactor < action.chance ){
            	Monster& monster = Monsters[monsterIndex];
            	
				int result = baseAction.act( playerIndex, action.id, action.minVal, action.maxVal, monster.Row, monster.Col );
            }
        }
    }
}

// TODO: as CurAffixes(droptype) can be reused to unify Item_AddAffixes/Prefix funcs for magic and rare
//----- (th3) -------------------------------------------------------------
Affix* CurAffixesMagic()
{
	switch(GameMode){
	case GM_COLISEUM: return AffixesColiseum;
	default: return Affixes;
	}
}
