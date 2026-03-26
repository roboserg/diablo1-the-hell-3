#include "stdafx.h"

//----- (th2) -------------------------------------------------------------
int HasSpaceForGold( uint playerIndex, int amount )
{
	Player& player = Players[playerIndex];
	for( int i = 0; i < player.InvItemCount && amount > 0; ++i ){
		Item& item = player.InventorySlots[ i ];
		if( item.ItemCode == IC_11_GOLD ){
			if( item.amount < MaxGoldInCell ){
				amount -= MaxGoldInCell - item.amount;
			}
		}
	}
	if( amount > 0 ){
		for( int y = InvRows - 1, ye = 0; y >= ye; --y ){
			for( int x = player.invCols - 1, xe = 0; x >= xe && amount > 0; --x ){
				if( !player.InvUsedAlt[ y ][ x ] ){
					amount -= MaxGoldInCell;
				}
			}
		}
	}
	return amount <= 0;
}

// th2, Новая функция. Автосбор золота при движении игрока
// Ее можно привязать к какому-нибудь новому суффиксу (не надо- Мор)
// Также, по-хорошему, ее нужно привязать к событию смены игроком занимаемой клетки,
// чтобы она постоянно не молотила
//----- (th2) -------------------------------------------------------------
void __fastcall GoldAutoPickup(int playerIndex)
{
	//ex(Players) ex(ItemsOnGround) ex(CurrentPlayerIndex) ex(NetSendCmdGItem)
	Player& player = Players[ playerIndex ];
	bool walking = false;
	if (player.CurAction == PCA_1_WALK_UP || player.CurAction == PCA_2_WALK_DOWN || player.CurAction == PCA_3_WALK_HORISONTAL) {
		walking = true;
	}
	if (!(Dungeon->genType || Dungeon->isQuest) || /*(MaxCountOfPlayersInGame > 1 && NetPlayerCount > 1) ||*/ IsINVPanelVisible /*|| !Scroll.dir*/ || !walking) {
		return;
	}
	int playerRow, playerCol;
	playerRow = player.Row;
	playerCol = player.Col;
	for( int orient = 0; orient < 9; ++orient ){
		if( orient < 8 ){ 
			int orientDif = abs( player.dir - orient);
			if( orientDif >= 3 && orientDif <= 5 ) continue; // с 3 клеток за спиной золото автоматом не подбираем
		}
		int row = playerRow + RowDelta[orient];
		int col = playerCol + ColDelta[orient];
		int itemNum = ItemMap[ row ][ col ]; 
		if( itemNum > 0 ){
			int itemIndex = itemNum - 1;
			Item& item = Items[ itemIndex ];
			if( item.ItemCode == IC_11_GOLD && ! item.gottenFromLand ){
				if( ! HasSpaceForGold( playerIndex, item.amount ) ) return;
                NetSendCmdGItem( 1, CMD_39_REQUESTGITEM, CurrentPlayerIndex, CurrentPlayerIndex, itemIndex );
				//track_repeat_walk( false );
				Items[ itemIndex ].gottenFromLand = 1;
				PlayLocalSound( Flip_DropSound[ ItemFlipTable[ item.GraphicValue ] ], row, col );
				//ItemsOnGroundMap[ row ][ col ] = 0;
				break;
			}
		}
	}
}

PlayerClass PlayerClasses[PC_COUNT] = {
	
// 0 Paladin
	{
	ClassNamePtrs[PC_0_WARRIOR],			// NamePtr
	{ InitialStr[PC_0_WARRIOR],  InitialMag[PC_0_WARRIOR], InitialDex[PC_0_WARRIOR], InitialVit[PC_0_WARRIOR] },	// StartStats
	//MaxStat[PC_0_WARRIOR],	// MaxStats
	ClassBlockBonusTable[PC_0_WARRIOR],	// Block
	NumberOfSubStepsByClass[PC_0_WARRIOR],	// SubSteps
	PS_26_ITEM_REPAIR,	// SkillIndex
	80, // LifeBase
	5, // ManaBase
	{ 1, 0, 100 },// BaseDamageMultipliers
	3,// Appearance
	{ BI_394_LIGHT_DAGGER , BI_395_BUCKLER, BI_362_LIGHT_HAMMER, BI_397_POTION_OF_HEALING, BI_397_POTION_OF_HEALING }, // StartItems
	{ S_736_WAR_13, S_763_WAR_34, S_756_WAR_27, S_764_WAR_35, S_737_WAR_14}	// Voices
	},
// 1 Scout
	{
	ClassNamePtrs[PC_1_ARCHER],			// NamePtr
	{ InitialStr[PC_1_ARCHER],  InitialMag[PC_1_ARCHER], InitialDex[PC_1_ARCHER], InitialVit[PC_1_ARCHER] },	// StartStats
	//MaxStat[PC_1_ARCHER],	// MaxStats
	ClassBlockBonusTable[PC_1_ARCHER],		// Block
	NumberOfSubStepsByClass[PC_1_ARCHER],	// SubSteps
	PS_9_INFRAVISION,			// SkillIndex
	50,							// LifeBase
	12,							// ManaBase
	{ 1, 1, 200 },				// BaseDamageM
	4,							// Appearance
	{ BI_393_SMALL_BOW, -1, -1, BI_397_POTION_OF_HEALING, BI_397_POTION_OF_HEALING }, // StartItems
	{ S_633_ROG_13, S_654_ROG_34, S_647_ROG_27, S_655_ROG_35, S_634_ROG_14}	// Voices
	},
// 2 Mage
	{ ClassNamePtrs[PC_2_MAGE],				// NamePtr
	{ InitialStr[PC_2_MAGE],  InitialMag[PC_2_MAGE], InitialDex[PC_2_MAGE], InitialVit[PC_2_MAGE] },	// StartStats
	//MaxStat[PC_2_MAGE],	// MaxStats
	ClassBlockBonusTable[PC_2_MAGE],		// Block
	NumberOfSubStepsByClass[PC_2_MAGE],		// SubSteps
	PS_27_STAFF_RECHARGE,		// SkillIndex
	25,							// LifeBase
	60,							// ManaBase
	{ 1, 0, 100 },				// BaseDamageM
	4,							// Appearance
	{ BI_5_WAND_OF_HOLY_BOLTS, -1, -1, BI_397_POTION_OF_HEALING, BI_397_POTION_OF_HEALING },		// StartItems
	{ S_530_SOR_13, S_551_SOR_34, S_544_SOR_27, S_552_SOR_35, S_531_SOR_14}	// Voices
	},
// 3 Monk
	{ 
	ClassNamePtrs[PC_3_MONK],				// NamePtr
	{ InitialStr[PC_3_MONK],  InitialMag[PC_3_MONK], InitialDex[PC_3_MONK], InitialVit[PC_3_MONK] }, // StartStats
	//MaxStat[PC_3_MONK],	// MaxStats
	ClassBlockBonusTable[PC_3_MONK],	// Block
	NumberOfSubStepsByClass[PC_3_MONK],	// SubSteps
	PS_33_TELEKINES,				// SkillIndex
	70,							// LifeBase
	12,							// ManaBase
	{ 1, 1, 150 },				// BaseDamageM
	8,							// Appearance
	{ BI_392_STAFF, -1, -1, BI_397_POTION_OF_HEALING, BI_397_POTION_OF_HEALING }, // StartItems
	{ S_850_MONK_13, S_871_MONK_34, S_864_MONK_27, S_872_MONK_35, S_851_MONK_14 } // Voices
	},
// 4 Assassin
	{
	ClassNamePtrs[PC_4_ROGUE],			// NamePtr
	{ InitialStr[PC_4_ROGUE],  InitialMag[PC_4_ROGUE], InitialDex[PC_4_ROGUE], InitialVit[PC_4_ROGUE] },	// StartStats
	//MaxStat[PC_4_ROGUE],	// MaxStats
	ClassBlockBonusTable[PC_4_ROGUE],	// Block
	NumberOfSubStepsByClass[PC_4_ROGUE],	// SubSteps
	PS_5_IDENTIFY,				// SkillIndex
	60,							// LifeBase
	20,							// ManaBase
	{ 1, 1, 200 },				// BaseDamageM
	3,							// Appearance
	{ BI_385_LIGHT_HAMMER, BI_363_SHARP_KNIFE, -1, BI_397_POTION_OF_HEALING, BI_397_POTION_OF_HEALING }, // StartItems
	{ S_633_ROG_13, S_654_ROG_34, S_647_ROG_27, S_655_ROG_35, S_634_ROG_14 } // Voices
	},
// 5 Gladiator
	{
	ClassNamePtrs[PC_5_SAVAGE],		// NamePtr
	{ InitialStr[PC_5_SAVAGE],  InitialMag[PC_5_SAVAGE], InitialDex[PC_5_SAVAGE], InitialVit[PC_5_SAVAGE] },	// StartStats
	//MaxStat[PC_5_SAVAGE],	// MaxStats
	ClassBlockBonusTable[PC_5_SAVAGE],	// Block
	NumberOfSubStepsByClass[PC_5_SAVAGE],// SubSteps
	PS_16_REFLECT,				// SkillIndex
	100,						// LifeBase
	0,							// ManaBase
	{ 1, 0, 100 },				// BaseDamageM
	3,							// Appearance
	{ BI_6_HATCHET,-1,-1, BI_397_POTION_OF_HEALING, BI_397_POTION_OF_HEALING }, // StartItems - new - 1 hatchet
    //{ BI_361_LIGHT_MACE, BI_396_CLUB, -1, BI_397_POTION_OF_HEALING, BI_397_POTION_OF_HEALING }, // StartItems - old - 2 weapons
	{ S_736_WAR_13, S_763_WAR_34, S_756_WAR_27, S_764_WAR_35, S_737_WAR_14 } // Voices
	},
};



// setting subclass attributes: starting/max stats, etc.
FullPlayerClass FullPlayerClasses[PFC_COUNT] = {
	
// 0 Warrior
	// warriors
	{
	FullClassNames[PFC_WARRIOR],
	{25, 5, 15, 20}, // цифры нач статов
	{600, 100, 400, 400}, // цифры макс статов
	{ BI_394_LIGHT_DAGGER, BI_395_BUCKLER, BI_362_LIGHT_HAMMER, BI_397_POTION_OF_HEALING, BI_397_POTION_OF_HEALING },
	},

	{
	FullClassNames[PFC_INQUISITOR],
	{25, 5, 15, 20}, // цифры нач статов
	{550, 175, 375, 400}, // цифры макс статов
	{ BI_394_LIGHT_DAGGER, BI_395_BUCKLER, BI_362_LIGHT_HAMMER, BI_397_POTION_OF_HEALING, BI_397_POTION_OF_HEALING },
	},

	{
	FullClassNames[PFC_GUARDIAN],
	{25, 0, 15, 25}, // цифры нач статов
	{750, 50, 200, 500}, // цифры макс статов
	{ BI_460_ESTOC, -1, BI_473_LONG_MACE, BI_397_POTION_OF_HEALING, BI_397_POTION_OF_HEALING },
	},

	{
	FullClassNames[PFC_TEMPLAR],
	{25, 5, 15, 20}, // цифры нач статов
	{500, 200, 400, 400}, // цифры макс статов
	{ BI_394_LIGHT_DAGGER, BI_395_BUCKLER, BI_362_LIGHT_HAMMER, BI_397_POTION_OF_HEALING, BI_397_POTION_OF_HEALING },
	},

	//archers
	{
	FullClassNames[PFC_ARCHER],
	{15, 5, 25, 20}, // цифры нач статов
	{250, 150, 800, 300}, // цифры макс статов
	{ BI_393_SMALL_BOW, -1, -1, BI_397_POTION_OF_HEALING, BI_397_POTION_OF_HEALING },
	},

	{
	FullClassNames[PFC_SCOUT],
	{15, 5, 30, 15}, // цифры нач статов
	{250, 200, 800, 250}, // цифры макс статов
	{ BI_393_SMALL_BOW, -1, -1, BI_397_POTION_OF_HEALING, BI_397_POTION_OF_HEALING },
	},

	{
	FullClassNames[PFC_SHARPSHOOTER],
	{15, 5, 25, 20}, // цифры нач статов
	{300, 200, 700, 300}, // цифры макс статов
	{ BI_393_SMALL_BOW, -1, -1, BI_397_POTION_OF_HEALING, BI_397_POTION_OF_HEALING },
	},

	{
	FullClassNames[PFC_TRAPPER],
	{15, 15, 20, 15}, // цифры нач статов
	{200, 400, 550, 350}, // цифры макс статов
	{ BI_1047_ARROW_TRAP_I, BI_395_BUCKLER, -1, BI_397_POTION_OF_HEALING, BI_397_POTION_OF_HEALING },
	},

	//mages
	{
	FullClassNames[PFC_MAGE],
	{10, 30, 10, 15}, // цифры нач статов
	{150, 900, 150, 300}, // цифры макс статов
	{ BI_5_WAND_OF_HOLY_BOLTS, BI_1115_ORB, -1, BI_397_POTION_OF_HEALING, BI_397_POTION_OF_HEALING },
	},

	{
	FullClassNames[PFC_ELEMENTALIST],
	{10, 30, 10, 15}, // цифры нач статов
	{150, 900, 150, 300}, // цифры макс статов
	{ BI_1077_SMOKED_SPHERE, BI_1115_ORB, -1, BI_261_POTION_OF_MANA, BI_261_POTION_OF_MANA },
	},

	{
	FullClassNames[PFC_DEMONOLOGIST],
	{10, 30, 10, 15}, // цифры нач статов
	{150, 900, 150, 300}, // цифры макс статов
	{ BI_1074_HATRED_EFFIGY, BI_535_CORPSE_HEAD, -1, BI_192_HOLY_WATER, BI_192_HOLY_WATER },
	},

	{
	FullClassNames[PFC_NECROMANCER],
	{10, 30, 10, 15}, // цифры нач статов
	{150, 900, 150, 300}, // цифры макс статов
	{ BI_1076_BONE_WAND, BI_595_CRANIUM_SHIELD, -1, BI_192_HOLY_WATER, BI_192_HOLY_WATER },
	},

	{
	FullClassNames[PFC_BEASTMASTER],
	{10, 30, 10, 15}, // цифры нач статов
	{150, 900, 150, 300}, // цифры макс статов
	{ BI_1082_CEREMONIAL_DAGGER, BI_1006_QUASIT_HEART, -1, BI_192_HOLY_WATER, BI_192_HOLY_WATER },
	},
	
	{
	FullClassNames[PFC_WARLOCK],
	{10, 30, 10, 15}, // цифры нач статов
	{150, 900, 150, 300}, // цифры макс статов
	{ BI_1075_LIGHT_ROD, BI_814_BOOKLET_OF_BLACK_MAGIC, -1, BI_261_POTION_OF_MANA, BI_261_POTION_OF_MANA },
	},

	//MONX
	{
	FullClassNames[PFC_MONK],
	{15, 5, 25, 20}, // цифры нач статов
	{400, 100, 600, 400}, // цифры макс статов
	{ BI_392_STAFF, -1, -1, BI_397_POTION_OF_HEALING, BI_397_POTION_OF_HEALING },
	},

	{
	FullClassNames[PFC_KENSEI],
	{20, 0, 25, 20}, // цифры нач статов
	{350, 100, 700, 350}, // цифры макс статов
	{ BI_931_LIGHT_KANABO, -1, BI_912_TANTO, BI_397_POTION_OF_HEALING, BI_397_POTION_OF_HEALING },
	},

	{
	FullClassNames[PFC_SHUGOKI],
	{20, 0, 25, 20}, // цифры нач статов
	{500, 50, 450, 500}, // цифры макс статов
	{ BI_485_LONG_HATCHET, -1, -1, BI_397_POTION_OF_HEALING, BI_397_POTION_OF_HEALING },
	},

	{
	FullClassNames[PFC_SHINOBI],
	{20, 0, 25, 20}, // цифры нач статов
	{250, 150, 750, 350}, // цифры макс статов
	{ BI_931_LIGHT_KANABO, BI_1094_ROUNDED_SHIELD, BI_912_TANTO, BI_397_POTION_OF_HEALING, BI_397_POTION_OF_HEALING },
	},

	//ROGUES
	{
	FullClassNames[PFC_ROGUE],
	{15, 10, 20, 20}, // цифры нач статов
	{300, 400, 500, 300}, // цифры макс статов
	{ BI_385_LIGHT_HAMMER, BI_363_SHARP_KNIFE, -1, BI_397_POTION_OF_HEALING, BI_397_POTION_OF_HEALING },
	},

	{
	FullClassNames[PFC_ASSASSIN],
	{15, 10, 20, 20}, // цифры нач статов
	{350, 200, 600, 350}, // цифры макс статов
	{ BI_1036_CLAW_I , BI_395_BUCKLER, -1, BI_397_POTION_OF_HEALING, BI_397_POTION_OF_HEALING },
	},

	{
	FullClassNames[PFC_IRON_MAIDEN],
	{15, 10, 20, 20}, // цифры нач статов
	{300, 150, 550, 500}, // цифры макс статов
	{ BI_385_LIGHT_HAMMER, BI_506_THORNED_BUNDLE, BI_363_SHARP_KNIFE, BI_397_POTION_OF_HEALING, BI_397_POTION_OF_HEALING },
	},

	{
	FullClassNames[PFC_BOMBARDIER],
	{15, 15, 20, 15}, // цифры нач статов
	{300, 450, 500, 250}, // цифры макс статов
	{ BI_771_TOXIC_VIALS, BI_1103_LWS, -1, BI_397_POTION_OF_HEALING, BI_397_POTION_OF_HEALING },
	},

	//SAVAGES
	{
	FullClassNames[PFC_SAVAGE],
	{30, 0, 10, 25}, // цифры нач статов
	{800, 50, 200, 450}, // цифры макс статов
	{ BI_473_LONG_MACE, -1, BI_460_ESTOC, BI_397_POTION_OF_HEALING, BI_397_POTION_OF_HEALING },
	},

	{
	FullClassNames[PFC_BERSERKER],
	{30, 0, 10, 25}, // цифры нач статов
	{650, 50, 300, 500}, // цифры макс статов
	{ BI_6_HATCHET, -1, -1, BI_397_POTION_OF_HEALING, BI_397_POTION_OF_HEALING },
	},

	{
	FullClassNames[PFC_EXECUTIONER],
	{30, 0, 10, 25}, // цифры нач статов
	{900, 25, 25, 550}, // цифры макс статов
	{ BI_6_HATCHET, -1, -1, BI_397_POTION_OF_HEALING, BI_397_POTION_OF_HEALING },
	},

	{
	FullClassNames[PFC_THRAEX],
	{20, 0, 20, 25}, // цифры нач статов
	{550, 150, 400, 400}, // цифры макс статов // 165  165, 180 160
	{ BI_394_LIGHT_DAGGER , BI_395_BUCKLER, -1, BI_397_POTION_OF_HEALING, BI_397_POTION_OF_HEALING },
	},

	{
	FullClassNames[PFC_MURMILLO],
	{25, 0, 10, 30}, // цифры нач статов
	{700, 50, 250, 500}, // цифры макс статов
	{ BI_394_LIGHT_DAGGER , BI_395_BUCKLER, BI_362_LIGHT_HAMMER, BI_397_POTION_OF_HEALING, BI_397_POTION_OF_HEALING },
	},

	{
	FullClassNames[PFC_DIMACHAERUS],
	{25, 0, 20, 20}, // цифры нач статов
	{450, 100, 550, 400}, // цифры макс статов
	{ BI_361_LIGHT_MACE, BI_394_LIGHT_DAGGER, -1, BI_397_POTION_OF_HEALING, BI_397_POTION_OF_HEALING },
	},

	{
	FullClassNames[PFC_SECUTOR],
	{25, 0, 15, 25}, // цифры нач статов
	{550, 100, 400, 450}, // цифры макс статов
	{ BI_394_LIGHT_DAGGER , BI_395_BUCKLER, BI_362_LIGHT_HAMMER, BI_397_POTION_OF_HEALING, BI_397_POTION_OF_HEALING },
	},
	

};


// новая функция определения направления. в отличие от старых двух, медленней, 
// зато без ограничения на 15 клеток от кастера до цели. Плюс может работать и с 8 и с 16 направлениями.
// имеет небольшие расхождения с оригинальными функциями по границам между значениями
// предлагается вместо SelectMissileDirectionFrom16 и SelectMissileDirectionFrom8
int SelectMissileDirection(int casterRow, int casterCol, int targetRow, int targetCol, int framesCount)
{
	int deltaRow = targetRow - casterRow;
	int deltaCol = targetCol - casterCol;
	float angle = 0;
	if( deltaRow == 0 ){
		angle = deltaCol >= 0 ? 90.0f : 270.0f;
	}else{
		float range = sqrt((float)deltaRow * deltaRow + (float)deltaCol * deltaCol);
		float angleSin = float(deltaCol) / range;
		float angleCos = float(deltaRow) / range;
		float angleTan = angleSin / angleCos;
		float angle = float( atan(angleTan) * 180.0 / 3.14159 );
		if( angleCos <= 0 ){
			angle += 180.0;
		}
		if( angle < 0 ){
			angle += 360.0;
		}
	}
	angle -= 45.0;// поправка на 45 градусов из за того что 0 находится не на нуле, а на -45 градусах.
	if( angle < 0 ){
		angle += 360.0;
	}
	int direction = (int)floor(angle / 360.0 * framesCount + 0.5);
	Wrap(direction, framesCount);
	return direction;
}

#pragma region item_optimization

// Новая функция. Прорисовка вещей на теле
void DrawOnBodyItems()
{
	Player& player = Players[ CurrentPlayerIndex ];
	for( int currentOnBodyItemIndex = 0; currentOnBodyItemIndex < IS_10_7_Inventory; currentOnBodyItemIndex++ ){// Число 7 может меняться если будут введены новые вещи. Ну и обязательна нумерация вещей по порядку
		Item& onBodySlot = player.OnBodySlots[ currentOnBodyItemIndex ];
		if( onBodySlot.ItemCode == IC_M1_NONE ){// Если вещи в слоте нет идём к следующей
			continue;
		}
		ShadowItemSlot( InvSlots[ currentOnBodyItemIndex ].Left, InvSlots[ currentOnBodyItemIndex ].Down, InvSlots[ currentOnBodyItemIndex ].Width, InvSlots[ currentOnBodyItemIndex ].Heigth );// Это окраска розовым области
		int graphicValue = onBodySlot.GraphicValue + 12;
		char itemWidthTable = ItemWidthTable[ graphicValue ];
		char* itemsCELArray;

		// Поправка. Нужна для правильного размещения оружия и щита размеров меньше 2 на 3 в соответствующий слот 2 на 3
		int onBodySlotXCorrection = (InvSlots[ currentOnBodyItemIndex ].Width - ItemWidthTable[ graphicValue ]) >> 1;
		int onBodySlotYCorrection = (InvSlots[ currentOnBodyItemIndex ].Heigth - ItemHeightTable[ graphicValue ]) >> 1;
		// Это координаты вещи сразу с поправкой
		int leftItemPosition = InvSlots[ currentOnBodyItemIndex ].Left + onBodySlotXCorrection;
		int downItemPosition = InvSlots[ currentOnBodyItemIndex ].Down - onBodySlotYCorrection;

		itemsCELArray = GetItemSprites( graphicValue );

		int colorOfBorder = -1;
		if( Cur.InventoryCellID == currentOnBodyItemIndex ){// Если курсор над этим слотом
			colorOfBorder = 197;
			if( onBodySlot.MagicLevel ){
				colorOfBorder = 181/*-75*/;
			}
			if( !onBodySlot.IsReqMet ){
				colorOfBorder = 229/*-27*/;
			}
		}
		CEL_Draw( leftItemPosition, downItemPosition, itemsCELArray, graphicValue, itemWidthTable, 0, 8, (int)!onBodySlot.IsReqMet | onBodySlot.mirrorImage << 1, colorOfBorder );

		if( currentOnBodyItemIndex == IS_4_LeftHand && onBodySlot.EquippedLocation == EL_2_TWO_HANDED
		// #ifdef ALLOW_TWO_HANDED_IN_ONE
		 && (player.fullClassId != PFC_SAVAGE || !HasTrait(CurrentPlayerIndex, TraitId::MonkeyGrip) || onBodySlot.ItemCode != IC_1_SWORD && onBodySlot.ItemCode != IC_4_MACE)
		 //#endif
		 ){// Если это двуручное оружие в 4м слоте то бишь в левой руке, то рисуем его полупрозрачную копию в 5й слот то бишь в правой руке 
			ShadowItemSlot( InvSlots[ IS_5_RightHand ].Left, InvSlots[ IS_5_RightHand ].Down, InvSlots[ IS_5_RightHand ].Width, InvSlots[ IS_5_RightHand ].Heigth );
			DarkLevel = 0;
			TransparentMode = 1;
			uchar* surfaceDest;
			if( itemWidthTable != 28 ){
				surfaceDest = WorkingSurface + WorkingWidth * GUI_PanelWidth + InvSlots[ IS_5_RightHand ].Left;  //246391;
			}else{
				surfaceDest = WorkingSurface + WorkingWidth * GUI_PanelWidth + InvSlots[ IS_5_RightHand ].Left + 14; //24ORIGINAL_RESOLUTION_WIDTH5;
			}
			CEL_DrawShadow( surfaceDest, (int) itemsCELArray, graphicValue, itemWidthTable, 0, 8, onBodySlot.mirrorImage << 1 );
			TransparentMode = 0;
		}
	}
}
// Новая функция прорисовки вещей инвентаря
void DrawInventoryItems()// C предыдущей во многом похожи, но объеденить пока не выходит. Слишком много различий в представлении
{
	Player& player = Players[ CurrentPlayerIndex ];
	// Инвентарь
	for( int i = 0; i < IS_70_40_Inv_Count; i++ ){// Проходим по всем клеткам и если используемые, отмечаем розовым цветом
		if( player.InvUsed[ i ] ){
			//ShadowItemSlot(ItemCellPos[25 + i].X + InventoryIndentX, ItemCellPos[25 + i].Y + InventoryIndentY, cellSize, cellSize);
			ShadowItemSlot( InvSlots[IS_10_7_Inventory].Left + CELL_SIZE * (i % InvCols), InvSlots[IS_10_7_Inventory].Down - (InvRows - 1 - (int) (i / InvCols)) * CELL_SIZE, CELL_SIZE, CELL_SIZE );
		}
	}

	for( int i = 0; i < IS_70_40_Inv_Count; i++ ){
		int invItemIndex = (char) player.InvUsed[ i ];
		if( invItemIndex <= 0 ){// Если этот слот не обозначен как имеющий картинку
			continue;
		}
		Item& inventorySlot = player.InventorySlots[ invItemIndex - 1 ];
		int graphicValue = inventorySlot.GraphicValue + 12;
		char itemWidthTable = ItemWidthTable[ graphicValue ];
		char* itemsCELArray;
		// Можно координаты брать из массива, но удобней вычислять на месте. 10 - ширина инвентаря, 3 - высота уменьшеная на 1 
		int leftItemPosition = InvSlots[IS_10_7_Inventory].Left + CELL_SIZE * (i % InvCols);
		int downItemPosition = InvSlots[IS_10_7_Inventory].Down - (InvRows - 1 - (int) (i / InvCols)) * CELL_SIZE;

		itemsCELArray = GetItemSprites( graphicValue );

		int colorOfBorder = -1;
		if( Cur.InventoryCellID == invItemIndex - 1 + IS_10_7_Inventory ){ // Выбираем цвет обводки
			colorOfBorder = 197;
			if( inventorySlot.MagicLevel ){
				colorOfBorder = 181/*-75*/;
			}
			if( !inventorySlot.IsReqMet ){
				colorOfBorder = 229/*-27*/;
			}
		}
		CEL_Draw( leftItemPosition, downItemPosition, itemsCELArray, graphicValue, itemWidthTable, 0, 8, (int)!inventorySlot.IsReqMet | inventorySlot.mirrorImage << 1, colorOfBorder );
	}
}

#pragma endregion item_optimization

// th2
bool __fastcall MoveInOrientOrAboveNew( int monsterIndex, int orientation, uint orientIndent )
{
	if( !orientIndent ){// Если 0 то значит возвращаем проверку главного направления
		return MoveToDirectionIfMay( monsterIndex, orientation );
	}else if( MoveInOrientOrAboveNew( monsterIndex, orientation, orientIndent - 1 ) ){// Если нет, проверяем направления ближние к основному
		return true;// Если какое то из них подошло, так и возвращаем
	}

	int newOrientation;
	if( RNG(2) ){// Выбираем случайным образом в какую сторону поворот проверяется первый
		if( MoveToDirectionIfMay( monsterIndex, orientation - orientIndent ) ){
			return true;
		}
		newOrientation = orientation + orientIndent;
	}else{
		if( MoveToDirectionIfMay( monsterIndex, orientation + orientIndent ) ){
			return true;
		}
		newOrientation = orientation - orientIndent;
	}
	if( MoveToDirectionIfMay( monsterIndex, newOrientation ) ){// проверяем поворот в другую сторону если в первую из выбранных нельзя
		return true;
	}
	return false;
}




Item* findThrowableItem( int playerIndex )
{
	Player& player = Players[ playerIndex ];
	Item& leftHand = player.OnBodySlots[ IS_4_LeftHand ];
	Item& rightHand = player.OnBodySlots[ IS_5_RightHand ];
	if( leftHand.ItemCode == IC_18_FLASK  ||  leftHand.ItemCode == IC_19_TRAP ){
		return &leftHand;
	} else if( rightHand.ItemCode == IC_18_FLASK  ||  rightHand.ItemCode == IC_19_TRAP ){
		return &rightHand;
	} else{
		return nullptr;
	}

}

void Ice_Age_Abyss_Jesus_mode()
{	
	int tile = 386;
	do {
		TileBlockWalking[tile++] = 0;
	} while (tile <= 496);
	TileBlockWalking[506] = 0;
	TileBlockWalking[504] = 0;
	TileBlockWalking[503] = 0;
	TileBlockWalking[500] = 0;
	TileBlockWalking[498] = 0;
	tile = 534;
	do {
		TileBlockWalking[tile++] = 0;
	} while (tile <= 537);
}

void ReverseNumber(int& revNumber) 
{
	int changer = 0;
	while (revNumber != 0) {
		changer += revNumber % 10;
		revNumber /= 10;
		if (revNumber != 0) {
			changer *= 10;
		}
	}
	revNumber = changer;
}
