#include "stdafx.h"

DisplayObject InventoryPanelRect;
DisplayObject GoldSplitPanelRect;
int SlotInvStart, SlotBeltStart;
int HowMuchGoldYouWantToRemove;// 004D1108
bool IsGoldSplitPanelVisible;// 004D0E44
ITEM_SLOT LastInvSlotPicked = IS_0_Head;

DisplayObject InvSlots[ IS_count ];

// добавляем таблицу координат слотов
// таблица базовых слотов (типы и координаты )
BaseSlot BaseSlots[IS_count] = {
	{ 133,   2,	2,	2, EL_4_HEAD       }, // IS_0_Head
	{  90, 150,	1,	1, EL_5_FINGER     }, // IS_1_LeftRing
	{ 203, 150,	1,	1, EL_5_FINGER     }, // IS_2_RightRing
	{ 205,  32,	1,	1, EL_6_NECK       }, // IS_3_Neck
	{  18,  32,	2,	4, EL_1_ONE_HANDED }, // IS_4_LeftHand
	{ 249,  32,	2,	4, EL_1_ONE_HANDED }, // IS_5_RightHand
	{ 132,  76,	2,	3, EL_3_TORSO      }, // IS_6_Torso
	{ 133, 166, 2,	1, EL_9_WAIST      }, // IS_7_Waist
	{  18, 148, 2,	2, EL_10_HANDS     }, // IS_8_Hands
	{ 249, 148, 2,	2, EL_11_FEET      }, // IS_9_Feet
	{  17, 222, 10, 7, EL_7_INVENTORY  }, // IS_10_7_Inventory
	{ 205, 355,	8,	1, EL_8_BELT       }, // IS_11_8_Belt
};
// перед расширением структур в th2 необоходимо добавить версионирование данных
// Player -> Player2, PlayerInfo -> PlayerInfo2
// если применить наследование, но тогда новые слоты не встанут в массивы OnBodySlots[]

// Координаты левого НИЖНЕГО угла клетки слота
ItemCell ItemCells[117] = {
	{452,  31},// 0		IS_0_Head
	{480,  31},// 1		
	{452,  59},// 2		
	{480,  59},// 3		

	{365, 205},// 4		IS_1_LeftRing

	{567, 205},// 5		IS_2_RightRing

	{524,  59},// 6		IS_3_Neck

	{337, 104},// 7		IS_4_LeftHand
	{366, 104},// 8		
	{337, 132},// 9		
	{366, 132},// 10	
	{337, 160},// 11	
	{366, 160},// 12	

	{567, 104},// 13	IS_5_RightHand
	{596, 104},// 14	
	{567, 132},// 15	
	{596, 132},// 16	
	{567, 160},// 17	
	{596, 160},// 18	

	{452, 104},// 19	IS_6_Torso
	{480, 104},// 20	
	{452, 132},// 21	
	{480, 132},// 22	
	{452, 160},// 23	
	{480, 160},// 24	

	{ 0, 0 },  // 25	IS_7_Waist
	{ 0, 0 },  // 26

	{ 0, 0 },  // 27	IS_8_Hands
	{ 0, 0 },  // 28
	{ 0, 0 },  // 29
	{ 0, 0 },  // 30

	{ 0, 0 },  // 31	IS_9_Feet
	{ 0, 0 },  // 32
	{ 0, 0 },  // 33
	{ 0, 0 },  // 34

	{337, 250},// 35 25	IS_10_7_Inventory
	{366, 250},// 36 26	
	{394, 250},// 37 27	
	{423, 250},// 38 28	
	{451, 250},// 39 29	
	{480, 250},// 40 30	
	{509, 250},// 41 31	
	{538, 250},// 42 32	
	{567, 250},// 43 33	
	{596, 250},// 44 34	

	{337, 279},// 45 35	
	{366, 279},// 46 36	
	{394, 279},// 47 37	
	{423, 279},// 48 38	
	{451, 279},// 49 39	
	{480, 279},// 50 40	
	{509, 279},// 51 41	
	{538, 279},// 52 42	
	{567, 279},// 53 43	
	{596, 279},// 54 44	

	{337, 308},// 55 45	
	{366, 308},// 56 46	
	{394, 308},// 57 47	
	{423, 308},// 58 48	
	{451, 308},// 59 49	
	{480, 308},// 60 50	
	{509, 308},// 61 51	
	{538, 308},// 62 52	
	{567, 308},// 63 53	
	{596, 308},// 64 54	

	{337, 336},// 65 55	
	{366, 336},// 66 56	
	{394, 336},// 67 57	
	{423, 336},// 68 58	
	{451, 336},// 69 59	
	{480, 336},// 70 60	
	{509, 336},// 71 61	
	{538, 336},// 72 62	
	{567, 336},// 73 63	
	{596, 336},// 74 64	

	{205, 385},// 75 65	IS_11_8_Belt
	{234, 385},// 76 66	
	{263, 385},// 77 67	
	{292, 385},// 78 68	
	{321, 385},// 79 69	
	{350, 385},// 80 70	
	{379, 385},// 81 71	
	{408, 385},// 82 72	
};

// ---- th3 -------------------------------------------------------------------------------
void SetupInvPanel()
{
	int beltIndentX = (ScreenWidth - GUI_Width) / 2 + Screen_LeftBorder;
	int beltIndentY = ScreenHeight - GUI_Height + Screen_TopBorder + 1;

	extern int SlotInvStart; SlotInvStart = 0;
	extern int SlotBeltStart; SlotBeltStart = 0;
	for( int baseSlot = IS_0_Head, c = 0; baseSlot < IS_count; ++baseSlot ){
		DisplayObject& slot = InvSlots[baseSlot];
		BaseSlot& base = BaseSlots[baseSlot];
		slot.Width  = (CELL_SIZE) * base.w;
		slot.Heigth = (CELL_SIZE) * base.h;
		slot.Left = base.x + (baseSlot != IS_11_8_Belt ? InventoryPanelRect.Left + Screen_LeftBorder : beltIndentX);
		slot.Top  = base.y + (baseSlot != IS_11_8_Belt ? InventoryPanelRect.Top + Screen_TopBorder : beltIndentY);
		if( baseSlot == IS_10_7_Inventory){
			// Ячейки инвентаря размером 29x29px
			slot.Width  = (CELL_SIZE + 1) * base.w;
			slot.Heigth = (CELL_SIZE + 1) * base.h;
		}
		slot.Right = slot.Left + slot.Width;
		slot.Down = slot.Top + slot.Heigth;
		for( int y = 0, cy = base.y + CELL_SIZE + 1; y < base.h; ++y ){
			int ysize = CELL_SIZE; // 28 px
			// Ячейки инвенрая имеют высоту в 29px
			if( baseSlot == IS_10_7_Inventory )
				ysize++;
			for( int x = 0, cx = base.x; x < base.w; ++x, ++c ){
				ItemCell& cell = ItemCells[c];
				int xsize = CELL_SIZE; // 28 px
				// Слоты инвентаря имеют ячейки размером 28px в ширину, а инвентарь и пояс -- 29px
				if( not( baseSlot, IS_4_LeftHand, IS_5_RightHand, IS_0_Head, IS_11_8_Belt, IS_6_Torso, IS_1_LeftRing, IS_2_RightRing)
					|| is(baseSlot, IS_10_7_Inventory, IS_11_8_Belt))
					xsize++;
				cell.x = cx;
				cell.y = cy;
				cell.equipLoc = base.equipLoc;
				cell.itemSlot = (ITEM_SLOT)baseSlot; // INVENTORY_SLOT
				if( !SlotInvStart && base.equipLoc == EL_7_INVENTORY ) SlotInvStart = c;
				if( !SlotBeltStart && base.equipLoc == EL_8_BELT ) SlotBeltStart = c;
				cx += xsize;
			}
			cy += ysize; 
		}
	}
}

//----- (th3) -------------------------------------------------------------
bool RightSwapAllowed(int playerIndex, Item& item)
{
	Player& player = Players[playerIndex];
	return item.ItemCode == IC_12_RING || OneHandSpecial(playerIndex, item);
}

//----- (0042118B) --------------------------------------------------------
void Inventory_LButtonClick()
{
	int playerIndex = CurrentPlayerIndex;
	Player& player = Players[playerIndex];
    if( Cur.GraphicsID < CM_12_ITEMS_PICS_START ){
        for( int i = 0; i < 3; ++i ){
            if( IsCursorInInvPanelRect( &WpnSwapBtnsRects[ i ] ) || IsCursorInInvPanelRect( &WpnSwapBtnsRects[ i + 3 ] ) ){
                ChangeAltWeaponPairTo( i );
                return;
            }
        }
		bool gearSwapping = FastInventoryItemSwap && (IsShiftPressed || (IsAltPressed && FastSwapRightOnAlt));
		int takenCell = TakeInvItemToCursor(playerIndex, CursorX, CursorY, gearSwapping);
		if( gearSwapping && ! IsShiftPressed && ! RightSwapAllowed(playerIndex, player.ItemOnCursor) ){
			gearSwapping = false;
		}
		if( gearSwapping && Cur.GraphicsID >= CM_12_ITEMS_PICS_START // fix shift-click gear swap item disapear
		 && player.ItemOnCursor.IsReqMet && not(player.ItemOnCursor.EquippedLocation, EL_7_INVENTORY, EL_8_BELT)){
			HandleGearSwap(takenCell);
		}
    }else{
		PutCursorItemToInv(playerIndex, CursorX, CursorY);
	}
}

//----- (th2) -------------------------------------------------------------
void HandleGearSwap(int takenCell)
{
	Player& player = Players[CurrentPlayerIndex];
	if( player.ItemOnCursor.EquippedLocation <= EL_2_TWO_HANDED ){ // weapon
		if( LastInvSlotPicked >= IS_10_7_Inventory ){
			if( ! PutWeaponFromCursorToArm(CurrentPlayerIndex, takenCell) ) AutoPutCursorToInventoryOrDrop(true, takenCell);
		}else{
			AutoPutCursorToInventoryOrDrop();
		}
	}else{ // armor
		if( LastInvSlotPicked >= IS_10_7_Inventory ){
			if( ! PutArmorToBodySlots() ) AutoPutCursorToInventoryOrDrop(true, takenCell);
		}else{
			AutoPutCursorToInventoryOrDrop();
		}
	}
	SetCursorGraphics(CM_1_NORMAL_HAND);
}

//----- (004209A6) --------------------------------------------------------
int __fastcall TakeInvItemToCursor( int playerIndex, int mX, int mY, bool gearSwapping )
{
	int takenCell = -1;
	Player& player = Players[playerIndex];
	Item& cursorItem = player.ItemOnCursor;

	if( player.CurAction > PCA_3_WALK_HORISONTAL ){
		return takenCell;
	}
	IsGoldSplitPanelVisible = false;

	ShiftReleasedEvent = true;
	bool isHasGotToTheSlot = false;
	int cellID = 0;
	for( cellID = 0; cellID < SlotBeltStart + IS_8_Belt_Count; ++cellID ){
		ItemCell& cell = ItemCells[cellID];
		int x = cell.x;
		int y = cell.y;

		if( cell.itemSlot == IS_11_8_Belt ){
			x += (ScreenWidth - GUI_Width)/2;
			y += ScreenHeight - GUI_Height;
		}else{
			x += InventoryPanelRect.Left;
			y += InventoryPanelRect.Top;
		}

		if( mX >= x && mX < x + CELL_SIZE + 1
			&& mY >= y - CELL_SIZE - 1 && mY < y ){
				isHasGotToTheSlot = true;
				break;
		}
	}
	if( !isHasGotToTheSlot ){
		return takenCell;
	}

	cursorItem.ItemCode = IC_M1_NONE;
	int type = ItemCells[cellID].equipLoc;
	int baseSlot = ItemCells[cellID].itemSlot;
	LastInvSlotPicked = (ITEM_SLOT) baseSlot;

    if( baseSlot < IS_10_7_Inventory && !is(baseSlot, IS_4_LeftHand, IS_5_RightHand) ){
        if( /*!AllowBattleStriptease && MaxCountOfPlayersInGame == 1 && (GameMode == GM_NORMAL || GameMode == GM_HARD)*/
			Players[CurrentPlayerIndex].gameChanger & BIT(GC_2_BT_STRIP)){
            if( IsSomeMonstersActivated() ){
                return takenCell; //No items change during battle
            }
        }
    }

	if( baseSlot < IS_10_7_Inventory ){
		Item& item = player.OnBodySlots[baseSlot];
		if( item.ItemCode != IC_M1_NONE ){
            NetSendCmdDelItem( false, baseSlot );
			cursorItem = item;
			item.ItemCode = IC_M1_NONE;
		}
	}else if( baseSlot == IS_10_7_Inventory ){
		int invCellID = cellID - SlotInvStart;
		auto [row, col] = div(invCellID, InvCols);

		int underItemNumber = abs(player.InvUsedAlt[row][col]);
		if( underItemNumber ){

			for( int y = 0, ye = InvRows; y < ye; ++y ){
				for( int x = 0, xe = InvCols; x < xe; ++x ){
					if( abs(player.InvUsedAlt[y][x]) == underItemNumber ){
						if( takenCell == -1 )
							takenCell = y * InvCols + x;
						player.InvUsedAlt[y][x] = 0;
					}
				}
			}

			int underItemIndex = underItemNumber - 1;
			int lastItemIndex = player.InvItemCount - 1; // было --player.InvItemCount, не оригинально
			int lastItemNumber = lastItemIndex + 1;

			Item& underItem = player.InventorySlots[underItemIndex];
			Item& lastItem = player.InventorySlots[lastItemIndex];

			cursorItem = underItem;
			--player.InvItemCount;

			if( player.InvItemCount > 0 && player.InvItemCount != underItemIndex ){
				memcpy(&underItem, &lastItem, sizeof(Item));
				for( int y = 0, ye = InvRows; y < ye; ++y ){
					for( int x = 0, xe = InvCols; x < xe; ++x ){
						char& curItemNumber = player.InvUsedAlt[y][x];
						if( curItemNumber == lastItemNumber ){
							curItemNumber = underItemNumber;
						}else if( curItemNumber == -lastItemNumber ){
							curItemNumber = -underItemNumber;
						}
					}
				}
			}
		}
	}else if( baseSlot == IS_11_8_Belt ){
		int beltIndex = cellID - SlotBeltStart;
		Item& item = player.BeltInventory[beltIndex];
		if( item.ItemCode != IC_M1_NONE ){
			cursorItem = item;
			item.ItemCode = IC_M1_NONE;
		}
	}

	if( cursorItem.ItemCode == IC_M1_NONE ){
		return takenCell;
	}

    if( IsShiftPressed && IsVisualTradePanelVisible ){
        if( CurrentVisualTradeMode != VTM_Elder ){
            if( VisualTrade_TryToSellItem() ){
                return takenCell;
            }
        }
    }
    
    if( IsShiftPressed && IsStashPanelVisible && baseSlot >= IS_10_7_Inventory ){
        if( AddItemToStashFromCursor() ){ // TODO: add playerIndex here
            PlayGlobalSound( S_56_I_INVGRAB );
            return takenCell;
        }
    }

	if( IsShiftPressed && IsTransmutePanelVisible && baseSlot >= IS_10_7_Inventory ){
		if( Transmute_AutoPutCursorItem(playerIndex) ){
			PlayGlobalSound( S_56_I_INVGRAB );
			return takenCell;
		}
	}

	if (IsShiftPressed 
		&& IsCraftPanelVisible 
		&& CurrentCraftPage == CraftPage::CP_Gems
		&& FindGemInfoByBaseItemIndex(player.ItemOnCursor.baseItemIndex)
		){
		int slot = -1;
		for (int i = 0; i < 3; i++)
		{
			if (GemCombineItems[i].ItemCode == IC_M1_NONE) {
				slot = i;
				break;
			}
		}
		if (slot != -1) {
			memcpy(&GemCombineItems[slot], &player.ItemOnCursor, sizeof(Item));
			PlayGlobalSound(S_56_I_INVGRAB);
			return takenCell;
		}
	}

	if( gearSwapping && ! IsShiftPressed && ! RightSwapAllowed(playerIndex, cursorItem) ){
		gearSwapping = false;
	}
	if ((DropItemOnCtrl || (IsController() && !XinputNotInUse(true))) && IsCtrlPressed && Cur.InventoryCellID <= IS_50_47_Belt_End) {
		if( ! gearSwapping ){
			DropCursorItemBeforeTrig();
			if( NetItem ) SetCursorGraphics(cursorItem.GraphicValue + CM_12_ITEMS_PICS_START);
			FixItemCursor(-1);
			return takenCell;
		}
	}

	if( IsShiftPressed
		&& IsMayCursorItemPutToBelt()
		&& CountOfItemsOnBelt() < IS_8_Belt_Count ){
			AutoPutCursorToInventoryOrDrop();
			RecalcPlayer( playerIndex, 1 );
			if( playerIndex == CurrentPlayerIndex ){
				PlayGlobalSound( S_56_I_INVGRAB );
			}
	}else{
		if( cursorItem.ItemCode == IC_11_GOLD ){
			player.TotalGold = CalcTotalGold(playerIndex);
		}
		RecalcPlayer( playerIndex, 1 );
		CheckItemStats(playerIndex);
		if( playerIndex == CurrentPlayerIndex ){
			PlayGlobalSound( S_56_I_INVGRAB );
			SetCursorGraphics(cursorItem.GraphicValue + CM_12_ITEMS_PICS_START);
			if( !(gearSwapping && player.ItemOnCursor.IsReqMet && not(player.ItemOnCursor.EquippedLocation, EL_7_INVENTORY, EL_8_BELT))) FixItemCursor(-1);
		}
	}
	return takenCell;
}

//----- (th2) -------------------------------------------------------------
bool areArmItemsCompatible( const Item* lhs, const Item* rsh, int wearDual )
{
	if( lhs->ItemCode == IC_M1_NONE || rsh->ItemCode == IC_M1_NONE ){
		return true;
	}
	enum ARM_ONE_HANDED_ITEM_TYPE : unsigned
	{
		UNKNOWN = 0,
		WEAPON,
		SHIELD,
		FLASK,
	};
	enum ARM_ONE_HANDED_ITEM_TYPE_FLAG : unsigned
	{
		UNKNOWN_FLAG = (1u << UNKNOWN),
		WEAPON_FLAG = (1u << WEAPON),
		SHIELD_FLAG = (1u << SHIELD),
		FLASK_FLAG = (1u << FLASK)
	};
	ARM_ONE_HANDED_ITEM_TYPE leftItemType = UNKNOWN;
	if( lhs->TypeID == ITEM_1_WEAPON ){
		leftItemType = ( lhs->ItemCode == IC_18_FLASK || lhs->ItemCode == IC_19_TRAP ) ? FLASK : WEAPON ;
	}else if( lhs->TypeID == ITEM_2_ARMOR ){
		leftItemType = SHIELD;
	}
	ARM_ONE_HANDED_ITEM_TYPE rightItemType = UNKNOWN;
	if( rsh->TypeID == ITEM_1_WEAPON ){
		rightItemType = ( rsh->ItemCode == IC_18_FLASK || rsh->ItemCode == IC_19_TRAP ) ? FLASK : WEAPON;
	}else if( rsh->TypeID == ITEM_2_ARMOR ){
		rightItemType = SHIELD;
	}
	if( leftItemType == rightItemType ){
		return leftItemType == WEAPON && wearDual & 1 || leftItemType == SHIELD && wearDual & 2;
	}else{
		int combinationMask = ( 1u << leftItemType ) | ( 1u << rightItemType );
		return combinationMask == ( WEAPON_FLAG | SHIELD_FLAG ) || combinationMask == ( FLASK_FLAG | SHIELD_FLAG );
	}
}

//----- (0041FAD5) --------------------------------------------------------
void __fastcall PutCursorItemToInv( int playerIndex, int mX, int mY )
{
	Player& player = Players[playerIndex];
	Item& cursorItem = player.ItemOnCursor;

	SetupItemSizes(cursorItem.GraphicValue + CM_12_ITEMS_PICS_START);
	int xPos = mX + (Cur.ItemWidth / 2);
	int yPos = mY + (Cur.ItemHeight / 2);
	bool isHasGotToTheSlot = false;
	int cellID;
	for( cellID = 0; cellID < SlotBeltStart + IS_8_Belt_Count; ++cellID ){
		
		ItemCell& cell = ItemCells[cellID];
		int x = cell.x;
		int y = cell.y;
		int base = cell.itemSlot;
		if( base == IS_11_8_Belt ){
			x += (ScreenWidth - GUI_Width)/2;
			y += ScreenHeight - GUI_Height;
		}else{
			x += InventoryPanelRect.Left;
			y += InventoryPanelRect.Top;
		}
		if( xPos >= x && xPos < (x + CELL_SIZE + 1) ){ // ширина области ячейки в инвентаре (29)
			if( yPos >= (y - CELL_SIZE - 1) && yPos < y ){ // высота области ячейки в инвентаре (29)
				isHasGotToTheSlot = true;
				break;
			}
		}
		if( cellID == SlotInvStart - 1 ){ // перед началом инвентаря
			if( ! (ItemWidthCells & 1) ){ // even
				xPos -= CELL_SIZE / 2;
			}
			if( ! (ItemHeightCells & 1) ){ // even
				yPos -= CELL_SIZE / 2;
			}
		}
		if( cellID == SlotInvStart + IS_70_40_Inv_Count - 1 ){ // последняя клетка инвентаря
			if( ! (ItemHeightCells & 1) ){ // even
				yPos += CELL_SIZE / 2;
			}
		}
	}
	if( !isHasGotToTheSlot ){
		return;
	}


    int baseSlot = ItemCells[cellID].itemSlot;
    if( baseSlot < IS_10_7_Inventory && !is(baseSlot, IS_4_LeftHand, IS_5_RightHand) ){
        if( /*!AllowBattleStriptease && MaxCountOfPlayersInGame == 1 && (GameMode == GM_NORMAL || GameMode == GM_HARD)*/
			Players[CurrentPlayerIndex].gameChanger & BIT(GC_2_BT_STRIP)){
            if( IsSomeMonstersActivated() ){
                return; //No items change during battle
            }
        }
    }
    
	int targetEquippedLocation = ItemCells[cellID].equipLoc;
	bool allowPut = false;
	if( cursorItem.EquippedLocation == targetEquippedLocation ){
		allowPut = true;
	}
	if( targetEquippedLocation == EL_1_ONE_HANDED && cursorItem.EquippedLocation == EL_2_TWO_HANDED ){
		targetEquippedLocation = EL_2_TWO_HANDED;
		//#ifdef ALLOW_TWO_HANDED_IN_ONE
		if( player.fullClassId == PFC_SAVAGE && (cursorItem.ItemCode == IC_1_SWORD || cursorItem.ItemCode == IC_4_MACE) && HasTrait(playerIndex, TraitId::MonkeyGrip)){
			targetEquippedLocation = EL_1_ONE_HANDED;
		}
		//#endif
		allowPut = true;
	}
	if( cursorItem.EquippedLocation == EL_7_INVENTORY && targetEquippedLocation == EL_8_BELT ){
		#ifdef PROPOSAL
		allowPut = CanPutCursorToBelt(player);
		#endif
		allowPut = ItemWidthCells == 1 && ItemHeightCells == 1 && BaseItems[cursorItem.baseItemIndex].UseOnceFlag && cursorItem.IsReqMet && cursorItem.ItemCode != IC_11_GOLD;
	}
	int itemForReplaceNumber;
	if( targetEquippedLocation == EL_7_INVENTORY ){
		itemForReplaceNumber = 0;
		int invCellID = cellID - SlotInvStart;
		int invCellX = invCellID % InvCols;
		int invCellY = invCellID / InvCols;
		allowPut = true;
		if( cursorItem.ItemCode == IC_11_GOLD ){
			if( invCellX >= player.invCols ) return;
			int underItemNumber = player.InvUsedAlt[invCellY][invCellX];
			if( underItemNumber ){
				if( underItemNumber < 0 ){
					itemForReplaceNumber = -underItemNumber;
				}else if( player.InventorySlots[underItemNumber - 1].ItemCode != IC_11_GOLD ){
					itemForReplaceNumber = underItemNumber;
				}
			}
		}else{
			int startX = invCellID % InvCols - (ItemWidthCells - 1) / 2;
			startX = std::max(startX, 0);
			int endX = startX + ItemWidthCells;
			int startY = invCellID / InvCols - (ItemHeightCells - 1) / 2;
			startY = std::max(startY, 0);
			int endY = startY + ItemHeightCells;
			if( endX > player.invCols || endY > InvRows ){
				return;
			}
			// проверка на возможность положить предмет в инвентарь
			// можно положить только если под местом куда собираемся положить ничего нет
			// или если есть только один предмет, который мы и заменим на устанавливаемый
			for( int y = startY, ye = endY; y < ye; ++y ){
				for( int x = startX, xe = endX; x < xe; ++x ){
					int invItemCode = std::abs(player.InvUsedAlt[y][x]);
					if( invItemCode ){
						if( !itemForReplaceNumber ){
							itemForReplaceNumber = invItemCode;
						}else if( itemForReplaceNumber != invItemCode ){
							return;
						}
					}
				}
			}
		}
	}
	if( !allowPut ){
		return;
	}
	if( targetEquippedLocation != EL_7_INVENTORY && targetEquippedLocation != EL_8_BELT && !cursorItem.IsReqMet ){
		int soundIndex = S_M1_NO_SOUND;
		switch( player.ClassID ){
			case PC_0_WARRIOR:
			case PC_5_SAVAGE:	soundIndex = S_736_WAR_13;	break;
			case PC_1_ARCHER:
			case PC_4_ROGUE:		soundIndex = S_633_ROG_13;		break;
			case PC_2_MAGE:			soundIndex = S_530_SOR_13;		break;
			case PC_3_MONK:			soundIndex = S_850_MONK_13;			break;
		}
		if( soundIndex != S_M1_NO_SOUND ){
			PlayGlobalSound(soundIndex);
		}
		return;
	}
	if( playerIndex == CurrentPlayerIndex ){
		PlayGlobalSound(Flip_InventorySound[ItemFlipTable[cursorItem.GraphicValue]]);
	}
	int cursorGraphics = CM_1_NORMAL_HAND;
	Item& bodyItem = player.OnBodySlots[ baseSlot ];
	Item& leftHand = player.OnBodySlots[ IS_4_LeftHand ];
	Item& rightHand = player.OnBodySlots[ IS_5_RightHand ];
	Item& beltItem = player.BeltInventory[ cellID - SlotBeltStart ];
	int invCellID = cellID - SlotInvStart;
	int invCellX = invCellID % InvCols;
	int invCellY = invCellID / InvCols;
	int startX = std::max(invCellID % InvCols - (ItemWidthCells - 1) / 2, 0);
	int endX = startX + ItemWidthCells;
	int startY = std::max(invCellID / InvCols - (ItemHeightCells - 1) / 2, 0);
	int endY = startY + ItemHeightCells;
	/*
	if (bodyItem.SpellIndex && bodyItem.CurCharges > 0) {
		player.CurrentSpellNumber = bodyItem.SpellIndex;
		player.SpellType = SO_3_EQUIPED_ITEM;
	}*/
	if (is(targetEquippedLocation, EL_1_ONE_HANDED, EL_2_TWO_HANDED, EL_3_TORSO, EL_4_HEAD, EL_5_FINGER, EL_6_NECK, EL_9_WAIST, EL_10_HANDS, EL_11_FEET)
		&& cursorItem.SpellIndex && cursorItem.CurCharges > 0) {
		player.CurrentSpellNumber = cursorItem.SpellIndex;
		player.SpellType = SO_3_EQUIPED_ITEM;
	}
	switch ( targetEquippedLocation ){
	case EL_4_HEAD: case EL_5_FINGER: case EL_6_NECK: case EL_3_TORSO:
	case EL_9_WAIST: case EL_10_HANDS: case EL_11_FEET: // th2 only
        NetSendCmdChItem( false, baseSlot );
		if( bodyItem.ItemCode == IC_M1_NONE ){
			memcpy(&bodyItem, &cursorItem, sizeof(Item));
		}else{
			cursorGraphics = SwapItemsAndGetFirstItemGraphicsValue(&bodyItem, &cursorItem);
		}
		break;
	case EL_1_ONE_HANDED:
    {
        int wearDual = player.fullClassId == PFC_ROGUE || player.fullClassId == PFC_DIMACHAERUS || player.fullClassId == PFC_SAVAGE || player.fullClassId == PFC_BERSERKER;
        if( HasTrait( playerIndex, TraitId::TwoTowers ) ){
			wearDual |= 2;
		}
		bool itemIsCompatibleWithLeft = areArmItemsCompatible( &leftHand, &cursorItem, wearDual );
        bool itemIsCompatibleWithRight = areArmItemsCompatible( &rightHand, &cursorItem, wearDual );

        if( baseSlot == IS_5_RightHand )
        {
            if( rightHand.ItemCode == IC_M1_NONE )
            {
                // replace two-handed weapon. two-handed weapon moves to cursor
                if( leftHand.ItemCode != IC_M1_NONE && leftHand.EquippedLocation == EL_2_TWO_HANDED
//#ifdef ALLOW_TWO_HANDED_IN_ONE
                    && (player.fullClassId != PFC_SAVAGE || (leftHand.ItemCode != IC_1_SWORD && leftHand.ItemCode != IC_4_MACE) || !HasTrait(playerIndex, TraitId::MonkeyGrip ) )
//#endif
                    )
                {
                    NetSendCmdChItem( false, IS_4_LeftHand );
                    SwapItemsAndGetFirstItemGraphicsValue( &rightHand, &leftHand );
                    cursorGraphics = SwapItemsAndGetFirstItemGraphicsValue( &rightHand, &cursorItem );
                    break;
                }

                if( !itemIsCompatibleWithLeft )
                {
                    NetSendCmdChItem( false, IS_4_LeftHand );
                    SwapItemsAndGetFirstItemGraphicsValue( &rightHand, &leftHand );
                    cursorGraphics = SwapItemsAndGetFirstItemGraphicsValue( &rightHand, &cursorItem );
                }
                else
                {
                    NetSendCmdChItem( false, IS_5_RightHand );
                    memcpy( &rightHand, &cursorItem, sizeof( Item ) );
                }
                break;
            }
            else
            {
                if( itemIsCompatibleWithLeft )
                {
                    NetSendCmdChItem( false, IS_5_RightHand );
                    cursorGraphics = SwapItemsAndGetFirstItemGraphicsValue( &rightHand, &cursorItem );
                    break;
                }
                else if( itemIsCompatibleWithRight )
                {
                    NetSendCmdChItem( false, IS_4_LeftHand );
                    cursorGraphics = SwapItemsAndGetFirstItemGraphicsValue( &leftHand, &cursorItem );
                    break;
                }
                else
                {
                    // Incompatible items in both hands (maybe dual weapons). Need more complicated algorithm
                    return;
                }
            }
        }
        else
        { // baseSlot == IS_4_LeftHand
            if( leftHand.ItemCode == IC_M1_NONE )
            {
                if( !itemIsCompatibleWithRight )
                {
                    NetSendCmdChItem( false, IS_5_RightHand );
                    SwapItemsAndGetFirstItemGraphicsValue( &rightHand, &leftHand );
                    cursorGraphics = SwapItemsAndGetFirstItemGraphicsValue( &leftHand, &cursorItem );
                }
                else
                {
                    NetSendCmdChItem( false, IS_4_LeftHand );
                    memcpy( &leftHand, &cursorItem, sizeof( Item ) );
                }
            }
            else
            {
				if( itemIsCompatibleWithRight )
				{
                    NetSendCmdChItem( false, IS_4_LeftHand );
					cursorGraphics = SwapItemsAndGetFirstItemGraphicsValue( &leftHand, &cursorItem );
					break;
				}
				else if( itemIsCompatibleWithLeft )
				{
                    NetSendCmdChItem( false, IS_5_RightHand );
					cursorGraphics = SwapItemsAndGetFirstItemGraphicsValue( &rightHand, &cursorItem );
					break;
				}
				else
				{
					// Incompatible items in both hands (maybe dual weapons). Need more complicated algorithm
					return;
				}
            }
        }
    }
		break;
	case EL_2_TWO_HANDED:
        NetSendCmdDelItem( false, IS_5_RightHand );
		if( leftHand.ItemCode == IC_M1_NONE || rightHand.ItemCode == IC_M1_NONE ){
            NetSendCmdChItem( false, IS_4_LeftHand );
			if( leftHand.ItemCode == IC_M1_NONE && rightHand.ItemCode == IC_M1_NONE ){
				memcpy(&leftHand, &cursorItem, sizeof(Item));
			}else{
				if( leftHand.ItemCode == IC_M1_NONE ){
					SwapItemsAndGetFirstItemGraphicsValue(&leftHand, &rightHand);
				}
				cursorGraphics = SwapItemsAndGetFirstItemGraphicsValue(&leftHand, &cursorItem);
			}
		}else{
			Item tempItem;
			memcpy(&tempItem, &cursorItem, sizeof(Item));
			Item* item = &rightHand;
			if( rightHand.ItemCode != IC_5_SHIELD ){
				item = &leftHand;
			}
			memcpy(&cursorItem, item, sizeof(Item));
			if( playerIndex == CurrentPlayerIndex ){
				SetCursorGraphics(cursorItem.GraphicValue + CM_12_ITEMS_PICS_START);
			}else{
				SetupItemSizes(cursorItem.GraphicValue + CM_12_ITEMS_PICS_START);
			}

			bool isSecondItemPlaced = false;
			for( int i = 0, ie = IS_70_40_Inv_Count; i < ie && !isSecondItemPlaced; ++i ){
				isSecondItemPlaced = AutoPutCursorToCell(player, i, ItemWidthCells, ItemHeightCells, true);
			}

			memcpy(&cursorItem, &tempItem, sizeof(cursorItem));
			if( playerIndex == CurrentPlayerIndex ){
				SetCursorGraphics(cursorItem.GraphicValue + CM_12_ITEMS_PICS_START);
			}else{
				SetupItemSizes(cursorItem.GraphicValue + CM_12_ITEMS_PICS_START);
			}

			if( !isSecondItemPlaced ){
				return;
			}

			if( rightHand.ItemCode == IC_5_SHIELD ){
				rightHand.ItemCode = IC_M1_NONE;
			}else{
				leftHand.ItemCode = IC_M1_NONE;
			}
            NetSendCmdChItem( false, IS_4_LeftHand );
			if( leftHand.ItemCode == IC_M1_NONE && rightHand.ItemCode == IC_M1_NONE ){
				memcpy(&leftHand, &cursorItem, sizeof(Item));
			}else{
				if( leftHand.ItemCode == IC_M1_NONE ){
					SwapItemsAndGetFirstItemGraphicsValue(&leftHand, &rightHand);
				}
				cursorGraphics = SwapItemsAndGetFirstItemGraphicsValue(&leftHand, &cursorItem);
			}
		}
		break;
	case EL_7_INVENTORY:
		if( !itemForReplaceNumber ){
			if( cursorItem.ItemCode == IC_11_GOLD ){
				int underItemNumber = player.InvUsedAlt[invCellY][invCellX];
				if( underItemNumber <= 0 ){// возможна только ситуация == 0. если бы было отрицательное, значит было бы itemForReplace != 0
					// пустая клетка
					int placedItemIndex = player.InvItemCount++;
					int placedItemNumber = placedItemIndex + 1;
					Item& invItem = player.InventorySlots[placedItemIndex];
					memcpy(&invItem, &cursorItem, sizeof(Item));
					player.InvUsedAlt[invCellY][invCellX] = placedItemNumber;
					player.TotalGold += cursorItem.amount;

					SetGraphicToGold(invItem);// оптимизация
					if( invItem.amount > MaxGoldInCell ){
						invItem.GraphicValue = Gold_6_BigPic;
					}
					break;
				}else{
					// клетка с золотом
					int underItemIndex = underItemNumber - 1;
					Item& invItem = player.InventorySlots[underItemIndex];
					int goldSumm = invItem.amount + cursorItem.amount;
					if( goldSumm <= MaxGoldInCell ){
						invItem.amount = goldSumm;
						player.TotalGold += cursorItem.amount;
						SetGraphicToGold(invItem);// оптимизация
					}else{
						int goldToPut = MaxGoldInCell - invItem.amount;
						player.TotalGold += MaxGoldInCell - goldToPut;
						cursorItem.amount -= goldToPut;
						invItem.amount = MaxGoldInCell;
						SetGraphicToGold(invItem);// оптимизация
						SetGraphicToGold(cursorItem);// оптимизация
						cursorGraphics = cursorItem.GraphicValue + CM_12_ITEMS_PICS_START;
					}
				}
				break;
			}else{
				memcpy(&player.InventorySlots[player.InvItemCount++], &cursorItem, sizeof(Item));
				itemForReplaceNumber = player.InvItemCount;
			}
		}else{
			if( cursorItem.ItemCode == IC_11_GOLD ){
				player.TotalGold += cursorItem.amount;
			}
			int itemForReplaceIndex = itemForReplaceNumber - 1;
			cursorGraphics = SwapItemsAndGetFirstItemGraphicsValue(&player.InventorySlots[itemForReplaceIndex], &cursorItem);
			if( cursorItem.ItemCode == IC_11_GOLD ){
				player.TotalGold = CalcTotalGold(playerIndex);
			}
			for( int y = 0, ye = InvRows; y < ye; ++y ){
				for( int x = 0, xe = player.invCols; x < xe; ++x ){
					if( abs(player.InvUsedAlt[y][x]) == itemForReplaceNumber ){
						player.InvUsedAlt[y][x] = 0;
					}
				}
			}
		}
		if( endX > player.invCols || endY > InvRows ){
			return;
		}
		for( int y = startY, ye = endY; y < ye; ++y ){
			for( int x = startX, xe = endX; x < xe; ++x ){
				if( y == endY - 1 && x == startX ){
					player.InvUsedAlt[y][x] = itemForReplaceNumber;
				}else{
					player.InvUsedAlt[y][x] = -itemForReplaceNumber;
				}
			}
		}
		break;
	case EL_8_BELT:
		if( cursorItem.ItemCode != IC_11_GOLD ){
			if( beltItem.ItemCode == IC_M1_NONE ){
				memcpy(&beltItem, &cursorItem, sizeof(Item));
			}else{
				cursorGraphics = SwapItemsAndGetFirstItemGraphicsValue(&beltItem, &cursorItem);
				if( cursorItem.ItemCode == IC_11_GOLD ){
					player.TotalGold = CalcTotalGold(playerIndex);
				}
			}
		// остальные ветки нужны только для отображения текущего состояния кода. 
		// Никогда не выполняются потому что на пояс нельзя класть золото
		}else if( beltItem.ItemCode == IC_M1_NONE ){
			memcpy(&beltItem, &cursorItem, sizeof(Item));
			player.TotalGold += cursorItem.amount;
		}else if( beltItem.ItemCode != IC_11_GOLD ){
			player.TotalGold += cursorItem.amount;
			cursorGraphics = SwapItemsAndGetFirstItemGraphicsValue(&beltItem, &cursorItem);
		}else{
			int goldSumm = beltItem.amount + cursorItem.amount;
			if( goldSumm <= MaxGoldInCell ){
				beltItem.amount = goldSumm;
				player.TotalGold += cursorItem.amount;
				SetGraphicToGold(beltItem);// оптимизация
			}else{
				int goldToPut = MaxGoldInCell - beltItem.amount;
				player.TotalGold += goldToPut;
				cursorItem.amount -= goldToPut;
				beltItem.amount = MaxGoldInCell;
				SetGraphicToGold(beltItem);// оптимизация
				SetGraphicToGold(cursorItem);// оптимизация
				cursorGraphics = cursorItem.GraphicValue + CM_12_ITEMS_PICS_START;
			}
		}
		break;
	}
	RecalcPlayer(playerIndex, 1);
	if( playerIndex == CurrentPlayerIndex ){
		if( cursorGraphics == CM_1_NORMAL_HAND ){
			FixItemCursor(1);
		}
		SetCursorGraphics(cursorGraphics);
	}
}

//----- (004228F5) --------------------------------------------------------
char GetSlotMouseAbove_Inv()
{
	// Пока что оставлю эту кашу в таком виде, а позже обязательно надо будет переделать под новый метод.
	bool isHasGotToTheSlot = 0;
	int nSlot;
	int curX = CursorX - InventoryPanelRect.Left;
	int curY = CursorY - InventoryPanelRect.Top;
	
	for( nSlot = 0; nSlot < SlotBeltStart; ++nSlot ){ // inventory panel
		if( curX >= ItemCells[nSlot].x && curX < ItemCells[nSlot].x + (CELL_SIZE + 1) ){
			if( curY >= ItemCells[nSlot].y - (CELL_SIZE + 1) && curY < ItemCells[nSlot].y ){
				isHasGotToTheSlot = 1;
				break;
			}
		}
	}
	if( !isHasGotToTheSlot ){ // belt
		for( nSlot = SlotBeltStart; nSlot < SlotBeltStart + IS_8_Belt_Count; nSlot++){
			if( CursorX >= ItemCells[nSlot].x + (ScreenWidth - GUI_Width)/2 && CursorX < ItemCells[nSlot].x + (CELL_SIZE + 1) + (ScreenWidth - GUI_Width)/2 ){
				if( CursorY >= (ItemCells[nSlot].y - (CELL_SIZE + 1) + ScreenHeight - GUI_Height) && CursorY < (ItemCells[nSlot].y + ScreenHeight - GUI_Height)){
					isHasGotToTheSlot = 1;
					break;
				}
			}
		}
	}

	if( nSlot >= SlotBeltStart + IS_8_Belt_Count ){
		return -1;
	}
	ItemCell& cell = ItemCells[nSlot];
	int inventoryCellIndex = -1;
	Item* item = 0;
	CurFontColor = 0;
	Player& player = Players[CurrentPlayerIndex];
	InfoPanel_ClearBody();
	// InfoPanelHeader[0] = 0; // в оригинале этой строки нет
	if( cell.itemSlot < IS_10_7_Inventory ){ // on body
		inventoryCellIndex = cell.itemSlot;
		if( cell.itemSlot == IS_5_RightHand && !(player.OnBodySlots[IS_4_LeftHand].ItemCode == IC_M1_NONE || player.OnBodySlots[IS_4_LeftHand].EquippedLocation != EL_2_TWO_HANDED
		// #ifdef ALLOW_TWO_HANDED_IN_ONE
		|| (player.fullClassId == PFC_SAVAGE && HasTrait(CurrentPlayerIndex, TraitId::MonkeyGrip)) && (player.OnBodySlots[IS_4_LeftHand].ItemCode == IC_1_SWORD || player.OnBodySlots[IS_4_LeftHand].ItemCode == IC_4_MACE)
		// #endif
		 )){
			inventoryCellIndex = IS_4_LeftHand;
		}
	}else if( cell.itemSlot == IS_10_7_Inventory ){ // inventory
		int itemNumber = abs( player.InvUsed[nSlot - SlotInvStart] );
		if( !itemNumber ){
			return -1;
		}
		int itemIndex = itemNumber - 1;
		inventoryCellIndex = (uchar)itemIndex + IS_10_7_Inventory;
		item = &player.InventorySlots[itemIndex];
		// Добавляем квадрат нахождения вещи.
	}else{ // belt
		int nSlotOnBelt = nSlot - SlotBeltStart;
		item = &player.BeltInventory[nSlotOnBelt];
		if( player.BeltInventory[nSlotOnBelt].ItemCode == IC_M1_NONE ){
			return -1;
		}
		inventoryCellIndex = nSlotOnBelt + IS_50_47_Belt_Start;
	}

	if( (uchar) inventoryCellIndex < IS_10_7_Inventory ){
		item = &player.OnBodySlots[inventoryCellIndex];
	}

	if( item->ItemCode == IC_M1_NONE ){
		return -1;
	}
	if( item->ItemCode == IC_11_GOLD ){
		char* currency = formatGoldAmount(item->amount);
		sprintf(InfoPanelHeader, "%i gold %s", item->amount, currency);
		return inventoryCellIndex;
	}
	CurFontColor = ItemColor(*item);
	return inventoryCellIndex;
}

uint8_t __fastcall GetItemBackgroundColorType(const Item & item) {
	uint8_t itemColorType = 0;
	if (not(item.TypeID, ITEM_0_NONE, ITEM_4_GOLD) && not(item.ItemCode, IC_M1_NONE, IC_11_GOLD, IC_14_EAR)) {
		if (!item.IsReqMet) {
			itemColorType = 2;
		}

		if (is(item.MagicLevel, ML_1_MAGIC, ML_2_UNIQUE, ML_3_SET) && item.EquippedLocation > 0 && !item.Identified) {
			itemColorType = 1;
		}
	}
	return itemColorType;
}

//----- (0041E64B) --------------------------------------------------------
void DrawINVPanel()
{
	// вместо захардкоденых констант поставлены предвычесленные с учетом разрешения координаты

	Surface_DrawCEL(InventoryPanelRect.Left + Screen_LeftBorder, InventoryPanelRect.Down + Screen_TopBorder, (int*)InvPanelCEL, 1, InventoryPanelRect.Width);// Тут рисуется сама картинка инвентаря

	Player& player = Players[CurrentPlayerIndex];

	int leftWpnSwapImageLeft = InventoryPanelRect.Left + WpnSwapBtnsRects[0].left;
	int rightWpnSwapImageLeft = InventoryPanelRect.Left + WpnSwapBtnsRects[3].left;
	int swapImagesTop = WpnSwapBtnsRects[0].top + InventoryPanelRect.Top;
	int swapImagesWidth = 60;
	Surface_DrawCEL(leftWpnSwapImageLeft + Screen_LeftBorder, swapImagesTop + Screen_TopBorder, (int*)WpnSwapBtnImg, player.altWeaponIndex + 1, swapImagesWidth);
	Surface_DrawCEL(rightWpnSwapImageLeft + Screen_LeftBorder, swapImagesTop + Screen_TopBorder, (int*)WpnSwapBtnImg, player.altWeaponIndex + 1, swapImagesWidth);

	// оптимизация. В оригинале IS_10_7_Inventory вещей рисуются развернутым циклом по большей части
	// одинаковым кодом. Отличие лишь в захардкоденых координатах, рисовании двуручного оружия
	// и центрировании оружия(щитов) в слотах рук
	// оставлен оптимизированный код из-за большей понятности и использования неоригинального разрешения

	// адресация развернутого цикла
	// 0041E6D3 IS_0_Head
	// 0041E71D IS_1_LeftRing
	// 0041E8C2 IS_2_RightRing
	// 0041E9E2 IS_3_Neck
	// 0041EB0D IS_4_LeftHand
	// 0041ECF4 IS_5_RightHand
	// 0041EE44 IS_6_Torso

	// Условная подсветка предметов в инвентаре
	int curScrX = CursorX + Screen_LeftBorder;
	int curScrY = CursorY + Screen_TopBorder;
	int itemWidth = Cur.ItemWidth / 2 + (Cur.ItemWidth & 1);
	int itemHeight = Cur.ItemHeight / 2 + (Cur.ItemHeight & 1);
	int shadowColor = -1;
	uint8_t colorMark = 0;
	bool useRecolor = true;
	char getEquippedLocation[IS_10_7_Inventory] = {
		EL_4_HEAD,		// IS_0_Head
		EL_5_FINGER,	// IS_1_LeftRing
		EL_5_FINGER,	// IS_2_RightRing
		EL_6_NECK,		// IS_3_Neck
		EL_1_ONE_HANDED,// IS_4_LeftHand
		EL_1_ONE_HANDED,// IS_5_RightHand
		EL_3_TORSO,		// IS_6_Torso
		EL_9_WAIST,		// IS_7_Waist
		EL_10_HANDS,	// IS_8_Hands
		EL_11_FEET,		// IS_9_Feet
	};
	char getEquippedLocationSecond[IS_10_7_Inventory] = {
		EL_4_HEAD,		// IS_0_Head
		EL_5_FINGER,	// IS_1_LeftRing
		EL_5_FINGER,	// IS_2_RightRing
		EL_6_NECK,		// IS_3_Neck
		EL_2_TWO_HANDED,// IS_4_LeftHand
		EL_2_TWO_HANDED,// IS_5_RightHand
		EL_3_TORSO,		// IS_6_Torso
		EL_9_WAIST,		// IS_7_Waist
		EL_10_HANDS,	// IS_8_Hands
		EL_11_FEET,		// IS_9_Feet
	};

	extern bool InventoryBackgroundOldStyle;
	extern bool InventoryTurnOffRedColorItems;

	for( int slotIndex = 0, currentBodyItemIndexEnd = IS_10_7_Inventory; slotIndex < currentBodyItemIndexEnd; ++slotIndex ){
		Item& onBodySlot = player.OnBodySlots[slotIndex];
		DisplayObject& slot = InvSlots[slotIndex];
		
		// ниже блок кода для покраски фона инвентаря под предметами
		Item& curItem = player.ItemOnCursor;

		shadowColor = blColor.overcells; // цвет фона слотов инвентаря, доступных для взятого курсором предмета
		useRecolor = true;

		if (Cur.GraphicsID >= CM_12_ITEMS_PICS_START && curItem.ItemCode != IC_M1_NONE) {

			if (getEquippedLocation[slotIndex] == curItem.EquippedLocation || getEquippedLocationSecond[slotIndex] == curItem.EquippedLocation) {
				if (curScrX >= slot.Left - itemWidth
					&& curScrX <= slot.Right - itemWidth
					&& curScrY >= slot.Top - itemHeight
					&& curScrY <= slot.Down - itemHeight )
				{
					// устанавливаем цвет фона слота, если курсор с предметом НАД доступным ему слотом
					if (curItem.IsReqMet)
						shadowColor = blColor.overslot;
					else
						shadowColor = blColor.notavailable;
				}
				else if (slotIndex == IS_5_RightHand) { // Коррекция "правой руки"
					// Не отображаем подсветку на правом слоте для орудий дальнего боя взятых курсором
					if (player.fullClassId == PFC_ROGUE || player.fullClassId == PFC_DIMACHAERUS
						|| (player.fullClassId == PFC_SAVAGE && HasTrait(CurrentPlayerIndex, TraitId::MonkeyGrip))) {
						if(is(curItem.ItemCode, IC_3_BOW, IC_18_FLASK, IC_19_TRAP, IC_21_KNIFE, IC_22_MALLET, IC_23_PISTOL))
							shadowColor = -1;
					}
					else if (is(curItem.ItemCode, IC_1_SWORD, IC_2_AXE, IC_3_BOW, IC_4_MACE, IC_20_CLAW, IC_10_STAFF, IC_18_FLASK, IC_19_TRAP, IC_20_CLAW, IC_21_KNIFE, IC_22_MALLET, IC_23_PISTOL))
						shadowColor = -1;
				}
				else if (slotIndex == IS_4_LeftHand) { // Коррекция "левой руки"
					// Не отображаем подсветку на левом слоте для щитов (и подобным им предметам) взятых курсором
					if(curItem.ItemCode == IC_5_SHIELD
						// && player.OnBodySlots[IS_4_LeftHand].ItemCode != IC_5_SHIELD
						&& !(player.traits[0] == TraitId::TwoTowers || player.traits[1] == TraitId::TwoTowers))
							shadowColor = -1; // 208
				}
				if (shadowColor >= 160) {
					CustomShadowItemSlot(slot.Left, slot.Down, slot.Width, slot.Heigth, shadowColor);
					useRecolor = false;
				}
			}
			// useRecolor = false;  // разкоментить, если надо отключать обычный фон у предметов в слотах инвентаря
		}

		// Если предмета в слоте нет, переходим к следующему слоту
		if (onBodySlot.ItemCode == IC_M1_NONE) {
			continue; 
		}

		colorMark = InventoryBackgroundOldStyle ? 0 : GetItemBackgroundColorType(onBodySlot);
		
		// стандартная окраска фона инвентаря за предметами
		if (useRecolor) { // пропускаем перекраску, если уже покрашена выше по коду
			ShadowItemSlot(slot.Left, slot.Down, slot.Width, slot.Heigth, colorMark);
		}
		int graphicValue = onBodySlot.GraphicValue + CM_12_ITEMS_PICS_START;
		int itemWidth = ItemWidthTable[graphicValue];
		int itemHeight = ItemHeightTable[graphicValue];
		if( !itemWidth || !itemHeight ) continue;
		char* itemsCELArray;

		//if( slotIndex == IS_4_LeftHand ) __debugbreak();
		// поправка для центрирования вещей в слоте
		int x = slot.Left + (slot.Width - itemWidth) / 2;
		int y = slot.Down - (slot.Heigth - itemHeight) / 2;
		if( itemHeight >= CELL_SIZE * 4 ){
			y -= 2;
		}else if( itemHeight >= CELL_SIZE * 3 ){
			y -= 1;
		}
		itemsCELArray = GetItemSprites( graphicValue );

		int colorOfBorder = -1;
		if( Cur.InventoryCellID == slotIndex ){// Если курсор над этим слотом
			colorOfBorder = 197;// Выбираем цвет обводки
			if( onBodySlot.MagicLevel ){
				colorOfBorder = 181;
			}
			if( !onBodySlot.IsReqMet ){
				colorOfBorder = 229;
			}
		}
		CEL_Draw(x, y, itemsCELArray, graphicValue, itemWidth, 0, 8, (int)!(onBodySlot.IsReqMet || InventoryTurnOffRedColorItems /*|| Cur.InventoryCellID == slotIndex*/) | onBodySlot.mirrorImage << 1, colorOfBorder);
		
		if( slotIndex == IS_4_LeftHand && onBodySlot.EquippedLocation == EL_2_TWO_HANDED
		 //#ifdef ALLOW_TWO_HANDED_IN_ONE
		 && ( player.fullClassId != PFC_SAVAGE || !HasTrait(CurrentPlayerIndex, TraitId::MonkeyGrip) || onBodySlot.ItemCode != IC_1_SWORD && onBodySlot.ItemCode != IC_4_MACE )
		 //#endif
		 ){// Если это двуручное оружие в 4м слоте то бишь в левой руке, то рисуем его полупрозрачную копию в 5й слот то бишь в правой руке
			DisplayObject& rightHandSlotRect = InvSlots[IS_5_RightHand];
			ShadowItemSlot(rightHandSlotRect.Left, rightHandSlotRect.Down, rightHandSlotRect.Width, rightHandSlotRect.Heigth, colorMark);
			DarkLevel = 0;
			TransparentMode = 1;
			// поправка для центрирования оружия и щита
			int x = rightHandSlotRect.Left + (rightHandSlotRect.Width - itemWidth) / 2;
			int y = rightHandSlotRect.Down - (rightHandSlotRect.Heigth - itemHeight) / 2;
			if( itemHeight >= CELL_SIZE * 4 ){
				y -= 2;
			}else if( itemHeight >= CELL_SIZE * 3 ){
				y -= 1;
			}
			uchar* surfaceDest = WorkingSurface + YOffsetHashTable[y] + x;// + (itemWidth == CELL_SIZE ? CELL_SIZE/2 : 0); // вроде этот кусок больше не нужен
			CEL_DrawShadow(surfaceDest, (int)itemsCELArray, graphicValue, itemWidth, 0, 8, onBodySlot.mirrorImage << 1);
			TransparentMode = 0;
		}
	}

	// 0041EF6A
	// в качестве оптимизации вместо координат из массива ItemCellPos
	// используются предвычисленный на основе разрешения прямоугольник инвентаря
	// а координаты вычисляются на основе индекса клетки

	// перемещение "тени" предмета по рюкзаку
	if (Cur.GraphicsID >= CM_12_ITEMS_PICS_START) {
		ChangeItemBacklight(InvSlots[IS_10_7_Inventory].Left, InvSlots[IS_10_7_Inventory].Top, player.invCols, InvRows, 0, 0, 2);
	}

	// Проходим по всем клеткам и если используемые, отмечаем определённым цветом
	for( int row = 0; row < InvRows; ++row ){
		for( int col = 0; col < InvCols; ++col ){
			if( col >= player.invCols ){
				ShadowItemSlot(InvSlots[IS_10_7_Inventory].Left + col * (CELL_SIZE + 1), InvSlots[IS_10_7_Inventory].Down - (InvRows - 1 - row) * (CELL_SIZE + 1), CELL_SIZE, CELL_SIZE);
			}else if( player.InvUsedAlt[row][col] ){
				if (InventoryBackgroundOldStyle) {
					//ShadowItemSlot(ItemCellPos[25 + i].X + InventoryIndentX, ItemCellPos[25 + i].Y + InventoryIndentY, cellSize, cellSize);
					ShadowItemSlot(InvSlots[IS_10_7_Inventory].Left + col * (CELL_SIZE + 1), InvSlots[IS_10_7_Inventory].Down - (InvRows - 1 - row) * (CELL_SIZE + 1), CELL_SIZE, CELL_SIZE);
				}
				else {
					const char curItemIndex = abs(player.InvUsedAlt[row][col]) - 1;
					if (curItemIndex >= 0 && curItemIndex < IS_70_40_Inv_Count) {
						const Item& curItem = player.InventorySlots[curItemIndex];
						colorMark = GetItemBackgroundColorType(curItem);
						ShadowItemSlot(InvSlots[IS_10_7_Inventory].Left + col * (CELL_SIZE + 1), InvSlots[IS_10_7_Inventory].Down - (InvRows - 1 - row) * (CELL_SIZE + 1), CELL_SIZE, CELL_SIZE, colorMark);

					}
				}
			}
		}
	}

	// рисуем на клетках, обозначенных как имеющие картинку нашу картинку
	for( int row = 0; row < InvRows; ++row ){
		for( int col = 0; col < InvCols; ++col ){
			int invItemNumber = player.InvUsedAlt[row][col];
			if( invItemNumber <= 0 ){// Если этот слот не обозначен как имеющий картинку
				continue;
			}
			Item& inventorySlot = player.InventorySlots[invItemNumber - 1];
			int graphicValue = inventorySlot.GraphicValue + CM_12_ITEMS_PICS_START;
			char itemWidthTable = ItemWidthTable[graphicValue];
			char* itemsCELArray;
			int x = InvSlots[IS_10_7_Inventory].Left + col * (CELL_SIZE + 1);
			int y = InvSlots[IS_10_7_Inventory].Down - (InvRows - 1 - row) * (CELL_SIZE + 1);
			if( ItemHeightTable[graphicValue] >= CELL_SIZE * 3 ) y -= 3;
			else if( ItemHeightTable[graphicValue] >= CELL_SIZE * 2 ) y -= 1;

			// далее аналогично рисованию вещей на теле
			itemsCELArray = GetItemSprites( graphicValue );

			bool itemUnderRegularCursor = Cur.InventoryCellID == invItemNumber - 1 + IS_10_7_Inventory && Cur.GraphicsID < CM_12_ITEMS_PICS_START;

			// Выбираем цвет обводки предмета под курсором
			int colorOfBorder = -1;
			if( itemUnderRegularCursor ){
				colorOfBorder = 197;
				if( inventorySlot.MagicLevel ){
					colorOfBorder = 181;
				}
				if( !inventorySlot.IsReqMet ){
					colorOfBorder = 229;
				}
			}
			CEL_Draw(x, y, itemsCELArray, graphicValue, itemWidthTable, 0, 8, (int)!(inventorySlot.IsReqMet || InventoryTurnOffRedColorItems /* || itemUnderRegularCursor*/) | inventorySlot.mirrorImage << 1, colorOfBorder);
		}
	}
	
	// Total gold text
	char dest[32];
    int gold = Players[CurrentPlayerIndex].TotalGold;
    sprintf(dest, "gold: %i", gold);
    DrawLevelInfoText(InventoryPanelRect.Right - 300, InventoryPanelRect.Top + 448, dest, 3);
}

// This might be the function handling splitting gold piles. (drawing the window)
//----- (004070E8) --------------------------------------------------------
void __fastcall SplitGoldPile(int currentAmount)
{
	unsigned int i = 0;
	
	int xOffset = GoldSplitPanelRect.Left;
	int yOffset = GoldSplitPanelRect.Top;
	
	Surface_DrawCEL(xOffset + Screen_LeftBorder, yOffset + 295, (int*)CtrlPan_GolddropCEL, 1, GoldSplitPanelRect.Width);
	
	int textLeft = xOffset + 17;
	int textRight = xOffset + 251;
	sprintf(InfoPanelHeader, "You have %u gold", GoldYouHave);
	DrawText(textLeft, yOffset + 44, textRight, InfoPanelHeader, 3);
	sprintf(InfoPanelHeader, "%s.  How many do", formatGoldAmount(GoldYouHave));
	DrawText(textLeft, yOffset + 60, textRight, InfoPanelHeader, 3);
	DrawText(textLeft, yOffset + 78, textRight, "you want to remove?", 3);
	sprintf(InfoPanelHeader, "%u", currentAmount);
	DrawLevelInfoText(xOffset + 39, yOffset + 97, InfoPanelHeader, 0);
	
	int pentOffset = xOffset;
	if( currentAmount <= 0 ){
		pentOffset += 50;
	}else{
		pentOffset += 39;
		while( InfoPanelHeader[i] ){
			pentOffset += 1 + FontWidthSmall[FontIndexSmall[Codepage[InfoPanelHeader[i++]]]];
		}
	}
	Surface_DrawCEL(pentOffset + Screen_LeftBorder, yOffset + 257, (int*)PentSpn2CELPtr, PentSpnCurrentPicNumber, 12);
	if( IsMainDraw ) PentSpnCurrentPicNumber = (PentSpnCurrentPicNumber & 7) + 1;
}

//----- (00407217) -------------------------------------------------------- player
int __fastcall GoldSplitHandle(char Key)
{
	Player& player = Players[CurrentPlayerIndex];
	if( !IsGoldSplitPanelVisible ) return 0;
	if( player.CurLife < 64 ){
		IsGoldSplitPanelVisible = false;
		HowMuchGoldYouWantToRemove = 0;
		return 1;
	}
	switch( Key ){
	case VK_13_RETURN_KEY:
		if( HowMuchGoldYouWantToRemove > 0 ){
			GoldSplit(CurrentPlayerIndex, CurCellIndex);
		}
		IsGoldSplitPanelVisible = false;
		return 1;
	case VK_27_ESC_KEY:
		IsGoldSplitPanelVisible = false;
		HowMuchGoldYouWantToRemove = 0;
		return 1;
	case VK_8_BACKSPACE_KEY:
		HowMuchGoldYouWantToRemove /= 10;
		return 1;
	case VK_38_UP_ARROW_KEY:
		if( HowMuchGoldYouWantToRemove < GoldYouHave ){
			HowMuchGoldYouWantToRemove++;
		}
		return 1;
	case VK_40_DOWN_ARROW_KEY:
		if( HowMuchGoldYouWantToRemove > 0){
			HowMuchGoldYouWantToRemove--;
		}
		return 1;
	}
	if( (VK_48_0_KEY <= Key) && (Key <= VK_57_9_KEY) ){
		int NumOfGoldAfterAdd = HowMuchGoldYouWantToRemove * 10 + Key - VK_49_1_KEY + 1;
		if( NumOfGoldAfterAdd <= GoldYouHave ){
			HowMuchGoldYouWantToRemove = NumOfGoldAfterAdd;
		}
		return 1;
	}
	return 0;
}

//----- (00407346) -------------------------------------------------------- player
void __fastcall GoldSplit(int playerIndex, int cellIndex)
{
	Player& player = Players[playerIndex];
	Item& cursorItem = player.ItemOnCursor;
	if( cellIndex >= IS_50_47_Belt_Start ){
		int beltIndex = cellIndex - IS_50_47_Belt_Start;
		Item& item = player.BeltInventory[beltIndex];
		item.amount -= HowMuchGoldYouWantToRemove;
		if( item.amount <= 0 ){
			ClearBeltSlot(playerIndex, beltIndex);
		}else{
			ChangeGraphValueInBelt(playerIndex, beltIndex);
		}
	}else{
		int inventoryIndex = cellIndex - IS_10_7_Inventory;
		Item& item = player.InventorySlots[inventoryIndex];
		item.amount -= HowMuchGoldYouWantToRemove;
		if( item.amount <= 0 ){
			ClearInventorySlot(playerIndex, inventoryIndex);
		}else{
			ChangeGoldGraphicOnQuantity(playerIndex, inventoryIndex);
		}
	}
	SetPlayerHandItem(cursorItem, BI_0_GOLD);
	Item_MakeNonCollisionSeed(playerIndex, cursorItem);
	cursorItem.amount = HowMuchGoldYouWantToRemove;
	cursorItem.IsReqMet = true;
	SetGoldViewOnCursor(playerIndex);
	player.TotalGold = CalcTotalGold(playerIndex);
	HowMuchGoldYouWantToRemove = 0;
}

//----- (00422D3C) --------------------------------------------------------
void OpenGoldSplitPanel()
{
	Player& curPlayer  = Players[CurrentPlayerIndex];
	CurCellIndex       = Cur.InventoryCellID;

	GoldYouHave = curPlayer.InventorySlots[CurCellIndex - IS_10_7_Inventory].amount;

	HowMuchGoldYouWantToRemove = 0;
	IsGoldSplitPanelVisible = true;

	if( TalkPanelMode )
		CloseTalkPanel();
}

//----- (th2) -------------------------------------------------------------
void OpenInventoryPanel()
{
	IsSpellBookVisible = false;
	IsPerksPanelVisible = false;
	IsInfoWindowVisible = false;
	IsGoldSplitPanelVisible = false;
	IsINVPanelVisible = true;
}

//----- (th2) -------------------------------------------------------------
void CloseInventoryPanel()
{
	IsINVPanelVisible = false;
	IsGoldSplitPanelVisible = false;
	IsStashPanelVisible = false;
	VisualTrade_Close();
	Craft_Close();
	Enchant_Close();
	Quench_Close();
	Transmute_Close();
}
