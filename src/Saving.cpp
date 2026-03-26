#include "stdafx.h"

char* CurSaveData = 0;// 00697630

uint SaveVersion = -1;

extern void CheckInvalidInvItems(int);

//----- (th2) -------------------------------------------------------------
void LoadItemsActive()
{
	if( SaveVersion < 20 ){
		memzero(ItemActive);
		for( int i = 0; i < MaxItems_255; i++ ){ ItemAvailable[i] = i; }
		for( int i = 0; i < 127 * 2; i++ ){ GetNextByte(); }
		for( int i = 1; i < ItemsCount; i++ ){ ItemActive[i] = MaxItems_255 - i; }
		if( ItemsCount ) ItemAvailable[0] = MaxItems_255 - ItemsCount;
	}else{
		for( int i = 0; i < MaxItems_255; i++ ){ ItemActive[i] = (uchar)GetNextByte(); }
		for( int i = 0; i < MaxItems_255; i++ ){ ItemAvailable[i] = (uchar)GetNextByte(); }
	}
	for( int i = 0; i < ItemsCount; i++ ){ LoadItems(ItemActive[i]); }
}

//----- (th2) -------------------------------------------------------------
void LoadItemMap()
{
	if( SaveVersion < 20 ){
		memzero(ItemMap);
		for( int i = 0; i < 112 * 112; i++ ) GetNextByte();
		for( int i = 0; i < ItemsCount; i++ ){
			int itemIndex = ItemActive[i];
			Item& item = Items[itemIndex];
			ItemMap[ item.MapRow ][ item.MapCol ] = itemIndex + 1;
		}
	}else{
		for( int col = 0; col < FineMap_112; col++ ){
			for( int row = 0; row < FineMap_112; row++ ){
				ItemMap[ row ][ col ] = (uchar)GetNextByte();
			}
		}
	}
}

char* saveFileData = 0;
//----- (0042CE32) --------------------------------------------------------
void __fastcall LoadGame( int loadFromMainMenu )
{
	extern __int64 oldPlayerAvailableSpellMask; oldPlayerAvailableSpellMask = -1;
	FreeDungeonResources();
	DestroyTempSaves();

	uint loadedSize; 
	/*char**/ saveFileData = (char*)ReadSaveFile(SaveFile_Game, &loadedSize, 1);
	CurSaveData = saveFileData;
	int versionString = GetNextHtonl2();
	SaveVersion = 0;
	if( versionString != 'HELF' ){ // добавить поддержку версионности, для предотвращения морфинга в дальнейшем
		if( versionString == SaveSignature ){
			SaveVersion = GetNextHtonl();
		}else{
			TerminateWithError( "Invalid save signature" );
		}
	}
	#ifndef ALLOW_TH1_CONVERTATION 
	else{
		TerminateWithError( "Invalid version string" );
	}
	#endif
	if( SaveVersion < 24 ){
		GetNextBool(); // was IsQuestFloor
		GetNextHtonl(); // was QuestFloorIndex
		GetNextHtonl(); // was DungeonLevel
		GetNextHtonl(); // was DungeonType
	}
	int playerRow = GetNextHtonl();
	int playerCol = GetNextHtonl();
	IsINVPanelVisible = GetNextBool();
	IsCHARPanelVisible = GetNextBool();
	int monstersCount = GetNextHtonl();
	int itemsOnGroundCount = GetNextHtonl();
	int spellCastAmount = GetNextHtonl();
	int objectsCount = GetNextHtonl();
	for( int levelIndex = 0; levelIndex < (SaveVersion < 24 ? 25 : DungeonExpantionLimit); levelIndex++ ){ // TODO: continue here, add DungeonCount saving
		DungeonRandSeed[levelIndex] = GetNextHtonl2();
		if( SaveVersion < 24 ) GetNextHtonl(); // was DungeonLevelType
	}
	LoadPlayer(CurrentPlayerIndex);

	CheckInvalidInvItems( CurrentPlayerIndex );
	
	Player& player = Players[CurrentPlayerIndex];

	int activeBuffFlag = player.activeBuffFlag;
	ushort countOfReflectCharges = player.CountOfReflectCharges;

	Difficulty = player.Difficulty;
	LimitToRange(Difficulty, DL_0_HORROR, DL_COUNT - 1);

	for( int index = 0; index < (SaveVersion < 24 ? 51 : Quest_Count); index++ ){ // TODO: continue here, add Quest_Count saving
		LoadQuest(index);	
	}
	for( int index = 0; index < PlayersMax_4; index++){		
		LoadPortal(index);	
	}

	LoadGameLevel(loadFromMainMenu, LVL_4_NODIR);
	SyncInitPlr(CurrentPlayerIndex);
	SyncPlrAnim(CurrentPlayerIndex);

	PlayerRowPos = playerRow;
	MonstersCount = monstersCount;
	ItemsCount = itemsOnGroundCount;
	MissileAmount = spellCastAmount;
	PlayerColPos = playerCol;
	ObjectsCount = objectsCount;

	player.activeBuffFlag = activeBuffFlag;
	player.CountOfReflectCharges = countOfReflectCharges;
	if( player.SomeNewFlags & 1 ){
		IsFastWalkEnabled = true;
	}else{
		IsFastWalkEnabled = false;
	}

	{
		int* ptr = reinterpret_cast<int*>(TotalSlain);
		for( int i = 0, ie = countof(TotalSlain)/2; i < ie; i++){		
			*ptr++ = GetNextHtonl2();
		}
	}

	if( Dungeon->genType || Dungeon->isQuest ){

		for( int index = 0; index < Monsters_Max_Count;	index++){
			MonsterIndexes[index] = GetNextHtonl();
		}
		for( int index = 0; index < MonstersCount;	index++){	
			LoadMonster(MonsterIndexes[index]);		
		}

		for( int index = 0; index < Missiles_Count; index++){
			MissileIndexes[index] = GetNextWord();
		}
		for( int index = 0; index < Missiles_Count; index++){
			MissileIndexList[index] = GetNextWord();
		}
		for( int index = 0; index < MissileAmount; index++){			
			LoadMissile(MissileIndexes[index]);		
		}

		for( int index = 0; index < MaxObjects_127; index++){			
			ObjectActive[index] = GetNextByte();		
		}
		for( int index = 0; index < MaxObjects_127; index++){			
			ObjectAvailable[index] = GetNextByte();
		}
		for( int index = 0; index < ObjectsCount; index++){		
			LoadObject(ObjectActive[index]);			
		}

		for( int index = 0; index < ObjectsCount; index++){		
			SetDunTileForObject(ObjectActive[index]);			
		}

		LightsCount = GetNextHtonl();
		for( int index = 0; index < Lights_32_Count; index++){			
			LightIndexes[index] = GetNextByte();		
		}
		for( int index = 0; index < LightsCount; index++ ){			
			LoadObjectLight(LightIndexes[index]);	
		}

		VisionId = GetNextHtonl();
		VisionCount = GetNextHtonl();
		for( int index = 0; index < VisionCount; index++ ){		
			LoadPlayerVisibility(index);		
		}
	}

	LoadItemsActive();

	for( int index = 0; index < 128; index++ ){			
		CurSaveData++; // backward compatibility with now unused AlreadyDroppedUniqs, can be reused
	}

	// в оригинале данные в сэйве пишутся сначала по колонкам, потом по рядам
	for( int col = 0; col < FineMap_112; col++ ){
		for( int row = 0; row < FineMap_112; row++ ){
			LightMap[ row ][ col ] = GetNextByte();
		}
	}

	for( int col = 0; col < FineMap_112; col++ ){
		for( int row = 0; row < FineMap_112; row++ ){
			FlagMap[ row ][ col ] = GetNextByte();
		}
	}

	for( int col = 0; col < FineMap_112; col++ ){
		for( int row = 0; row < FineMap_112; row++ ){
			PlayerMap[ row ][ col ] = GetNextByte();
		}
	}

	LoadItemMap();

	if( Dungeon->genType || Dungeon->isQuest ){
		for( int col = 0; col < FineMap_112; col++ ){
			for( int row = 0; row < FineMap_112; row++ ){
				MonsterMap[ row ][ col ] = GetNextHtonl();
			}
		}

		for( int col = 0; col < FineMap_112; col++ ){
			for( int row = 0; row < FineMap_112; row++ ){
				DeathMonstersMap[ row ][ col ] = GetNextWord();
			}
		}
		
		for( int col = 0; col < FineMap_112; col++ ){
			for( int row = 0; row < FineMap_112; row++ ){
				BloodMap[ row ][ col ] = GetNextByte();
			}
		}

		for( int col = 0; col < FineMap_112; col++ ){
			for( int row = 0; row < FineMap_112; row++ ){
				ObjectsMap[ row ][ col ] = GetNextByte();
			}
		}

		for( int col = 0; col < FineMap_112; col++ ){
			for( int row = 0; row < FineMap_112; row++ ){
				LightMap[ row ][ col ] = GetNextByte();
			}
		}

		for( int col = 0; col < FineMap_112; col++ ){
			for( int row = 0; row < FineMap_112; row++ ){
				StaticLightMap[ row ][ col ] = GetNextByte();
			}
		}

		for( int col = 0; col < Map_40; col++ ){
			for( int row = 0; row < Map_40; row++ ){
				AutoMap[ row ][ col ] = GetNextBool();
			}
		}

		for( int col = 0; col < FineMap_112; col++ ){
			for( int row = 0; row < FineMap_112; row++ ){
				MissilesMap[ row ][ col ] = GetNextWord();
			}
		}
	}
	GriswoldMagicItemCount = GetNextHtonl();
	GriswoldItemsLevelParam = GetNextHtonl();
	for( int index = 0; index < PT_MagicItemsCount; index++ ){
		LoadMagicStoreItem(index);
	}
	VisualTrade_RefreshPage(VTP_BlacksmithPremium);
	AutomapMode = GetNextByte();
	AutomapZoomFactor = GetNextHtonl();
	extern int MinimapZoom;
	if( AutomapMode == 2 ) MinimapZoom = AutomapZoomFactor;
	void SetAutoMapZoom();
	SetAutoMapZoom();

	FreeMem(saveFileData);
	CurSaveData = 0;
	SyncAutomap();
	ResyncQuests();
	if( Dungeon->genType || Dungeon->isQuest ){
		ProcessLightList();
	}
	ChangeAllPlayersVisibility();
	ProcessVisionList();
	SetupMissilesAnimationsAfterLoading();
	RestoreScreenSurface();
	SetCursorGraphics(CM_1_NORMAL_HAND);
	BoolWithPlayer = 1;

	ItemUpdateTimer = 1;
    ValidateCurPlayer( true );
}

//----- (0042D384) --------------------------------------------------------
char GetNextByte()
{
	return *CurSaveData++;
}

ushort GetNextWord()
{
	uchar out[2];
	out[1] = *CurSaveData++;
	out[0] = *CurSaveData++;
	return *(ushort*)out;
}

//----- (0042D392) --------------------------------------------------------
uint GetNextHtonl()
{
	uchar out[4];
	out[3] = *CurSaveData++;
	out[2] = *CurSaveData++;
	out[1] = *CurSaveData++;
	out[0] = *CurSaveData++;
	return *(uint*)out;
}

//----- (0042D3CE) --------------------------------------------------------
int GetNextHtonl2()
{
	char out[4];
	out[3] = *CurSaveData++;
	out[2] = *CurSaveData++;
	out[1] = *CurSaveData++;
	out[0] = *CurSaveData++;
	return *(int*)out;
}

//----- (0042D40A) --------------------------------------------------------
bool GetNextBool()
{
	
	return *CurSaveData++ ? true : false;
}

//----- (th2) -------------------------------------------------------------
__forceinline void ReadSaveData ( void* dst, size_t size ){ memcpy( dst, CurSaveData, size ); CurSaveData += size; }
__forceinline void WriteSaveData( void* src, size_t size ){	memcpy( CurSaveData, src, size ); CurSaveData += size; }

//----- (th2) -------------------------------------------------------------
void LoadItemFull( Item* item )
{
	Item& i = *(Item*)CurSaveData;
	size_t savedItemSize = i.saveVersion > 0 && i.saveVersion <= CurSaveVersion ? StructSize<Item>(i.saveVersion) : StructSize<Item>(SaveVersion);
	ReadSaveData( item, savedItemSize );
	if( savedItemSize < sizeof( Item ) ){
		memset( (char*) item + savedItemSize, 0, sizeof( Item ) - savedItemSize );
	}
	if( i.saveVersion < 22 ){
		item->RequiredStrength  = i.unused_oldReqStat[0];
		item->RequiredMagic     = i.unused_oldReqStat[1];
		item->RequiredDexterity = i.unused_oldReqStat[2];
		item->RequiredVitality  = i.unused_oldReqStat[3];
		item->quality = i.dropType & 63;
		item->dropType &= ~63;
		if( (item->dropType & D_OLD_MAGIC_FIND) == D_OLD_MAGIC_FIND ){
			item->magicFindSeed = i.seed & 511;
			if( i.seed & 512 ) item->magicFindSeed = -item->magicFindSeed;
		}else{
			item->magicFindSeed = 0;
		}
	}
	if( i.saveVersion < 25 ){
		if( (item->dropType & D_OLD_USEFUL ) == D_OLD_USEFUL  ){ item->dropType &= ~D_OLD_USEFUL;  item->dropType |=  D_USEFUL;  }
		if( (item->dropType & D_OLD_RARE   ) == D_OLD_RARE    ){ item->dropType &= ~D_OLD_RARE;    item->dropType |=  D_RARE;    }
		if( (item->dropType & D_OLD_ENCHANT) == D_OLD_ENCHANT ){ item->dropType &= ~D_OLD_ENCHANT; item->dropType |=  D_ENCHANT | D_ENCHANT_V1; }
		if( item->MagicLevel == 4 /*ML_4_ENCHANT_OLD*/ ) item->MagicLevel = ML_0_USUAL;
	}
	item->saveVersion = CurSaveVersion;
}

//----- (0042D421) --------------------------------------------------------
void __fastcall LoadPlayer(int playerIndex)
{
	Player& player = Players[playerIndex];
	size_t readStart = (size_t)CurSaveData;
	ReadSaveData( &player, offsetof( Player, Player::OnBodySlots ) ); // TODO: wrong offset for load save if xpGain expanded
	for( int i = 0; i < (SaveVersion ? 10 : 7); ++i ) LoadItemFull( &player.OnBodySlots[ i ] );
	if( SaveVersion == 0 ){ // th1, hf
		player.OnBodySlots[ IS_7_Waist      ].ItemCode = IC_M1_NONE;
		player.OnBodySlots[ IS_8_Belt_Count ].ItemCode = IC_M1_NONE;
		player.OnBodySlots[ IS_9_Feet       ].ItemCode = IC_M1_NONE;
	}
	for( int i = 0; i < (SaveVersion < 12 ? 40 : 70); ++i ) LoadItemFull( &player.InventorySlots[ i ] );
	if( SaveVersion < 12 ){
		for( int i = 40; i < 70; ++i ){
			player.InventorySlots[i].ItemCode = IC_M1_NONE;
			player.InvUsed[i] = 0;
		}
	}
	ReadSaveData( &player.InvItemCount, sizeof( player.InvItemCount ) + sizeof(player.InvUsed[0]) * (SaveVersion < 12 ? 40 : 70) );
	for( int i = 0; i < 8 + 1 /*cursor*/; ++i ) LoadItemFull( &player.BeltInventory[ i ] );
	ReadSaveData( &player.MinDamageFromItem, offsetof(Player, Player::StayAnimCel) - offsetof( Player, Player::MinDamageFromItem) );
	size_t readed = (size_t)CurSaveData - readStart;
	if( SaveVersion <= 1 ){
		memset( &player.goldFind, 0, sizeof(Player) - offsetof(Player, Player::goldFind) );
	}else{
		size_t savedPlayerSize = StructSize<Player>(SaveVersion);
		size_t readSize = savedPlayerSize - readed - (offsetof(Player, Player::goldFind) - offsetof(Player, Player::StayAnimCel));
		//if( (int)readSize < 0 ) __debugbreak();
		if (SaveVersion >= 18) {
			ReadSaveData(&player.goldFind, readSize);
			if (sizeof(Player) > savedPlayerSize) {
				memset((char*)&player.goldFind + readSize, 0, sizeof(Player) - savedPlayerSize);
			}
		}
		else
		{
			ReadSaveData(&player.goldFind, offsetof(Player, Player::perk) - offsetof(Player, Player::goldFind));
			ReadSaveData(&player.perk, 100);
			ReadSaveData(&player.subclassID, offsetof(Player, Player::align3) - offsetof(Player, Player::subclassID) + 3);
		}
		
	}
	if( player.altWeaponIndex >= 3 ){
	    player.altWeaponIndex = 0;
    }
	if( SaveVersion < 21 ){
		player.ReservedCharLevel = player.CharLevel = (char)player.CharLevel;
		player.Xp = (int)player.Xp;
		player.NextLevelUp = (int)player.NextLevelUp;
	}
	if( SaveVersion < 22 ){
		player.CurrentSeedRun    = player.currentSeedRun_reserved;
	}
	if( SaveVersion < 23 ){
		for( int i = 0; i < 64; ++i ) player.SpellLevels[i] = player.unused_oldSpellLevels[i];
		for( int i = 64; i < 128; ++i ) player.SpellLevels[i] = 0;
	}
	NonGameplaySeed = player.seed2;
}

//----- (0042D44B) --------------------------------------------------------
void __fastcall LoadMonster(int monsterIndex)
{
	ReadSaveData(&Monsters[monsterIndex], offsetof(Monster, Monster::Name) );
	// (20) расширение номера босса 0042D46E
	// Конвертация старой версии в новую
	Monster& monster = Monsters[monsterIndex];
	if( monster.BossID ){
	 	monster.newBossId = monster.BossID;
	 	monster.BossID = 0;
	}
	if( monster.unused_oldMonsterLevel){
		monster.MonsterLevel = monster.unused_oldMonsterLevel;
		monster.unused_oldMonsterLevel = 0;
	}
	PrepareLoadedMonster(monsterIndex);
}

//----- (0042D481) --------------------------------------------------------
void __fastcall LoadMissile(int missileIndex)
{
	ReadSaveData(&Missiles[missileIndex], sizeof(Missile) );
}

//----- (0042D4AB) --------------------------------------------------------
void __fastcall LoadObject(int objectIndex)
{
	ReadSaveData(&Objects[objectIndex], sizeof(Object) );
}

//----- (0042D4CD) --------------------------------------------------------
void __fastcall LoadItems(int itemOnGroundIndex)
{
	LoadItemFull( &Items[ itemOnGroundIndex ] );
	SetUniqueItemCELFile(itemOnGroundIndex);
}

//----- (0042D503) --------------------------------------------------------
void __fastcall LoadMagicStoreItem(int magicStoreItemIndex)
{
	LoadItemFull( &MagicItemsStoreArray[magicStoreItemIndex] );
}

//----- (0042D52D) --------------------------------------------------------
void __fastcall LoadQuest(int questIndex)
{
	Quest tmp;
	Quest& quest = questIndex < Quest_Count ? Quests[questIndex] : tmp;
	ReadSaveData( &quest, sizeof(Quest) );
	Dungeon.returnRow = GetNextHtonl(); // TODO: check for needing to save it 50 times
	Dungeon.returnCol = GetNextHtonl();
	Dungeon.returnLvl = (DUNGEON)GetNextHtonl(); // TODO: continiue here, size change to byte
	if( SaveVersion < 24 ) GetNextHtonl(); // was SPQuestDungeonType
	DiabloQuestTimer = GetNextHtonl();
}

//----- (0042D581) --------------------------------------------------------
void __fastcall LoadObjectLight(int objectLightIndex)
{
	ReadSaveData(&LightList[objectLightIndex], sizeof(Light));
}

//----- (0042D5A3) --------------------------------------------------------
void __fastcall LoadPlayerVisibility(int playerVisibilityIndex)
{
	ReadSaveData(&VisionList[playerVisibilityIndex], sizeof(Light));
}

//----- (0042D5C5) --------------------------------------------------------
void __fastcall LoadPortal(int entryPointIndex)
{
	ReadSaveData(&Portals[entryPointIndex], sizeof(Portal));
}


//----- (0042D5E8) --------------------------------------------------------
void SaveGame()
{
	uchar* ptrSaveData = SaveBuffer_Dungeon;
	SaveVersion = CurSaveVersion; // for buffer save/load 
	CurSaveData = (char*)ptrSaveData;
	PutNextHtonl2(SaveSignature);
	PutNextHtonl(CurSaveVersion); // сейв th2 версии CurVersion
	PutNextHtonl(PlayerRowPos);
	PutNextHtonl(PlayerColPos);
	PutNextBool(IsINVPanelVisible);
	PutNextBool(IsCHARPanelVisible);
	PutNextHtonl(MonstersCount);
	PutNextHtonl(ItemsCount);
	PutNextHtonl(MissileAmount);
	PutNextHtonl(ObjectsCount);

	Player& player = Players[CurrentPlayerIndex];

	for( int dun = 0; dun < DungeonExpantionLimit; dun++ ){
		PutNextHtonl2(DungeonRandSeed[dun]);
	}

	player.Difficulty = Difficulty;
	if( IsFastWalkEnabled ){
		player.SomeNewFlags |= 1;
	}else{
		player.SomeNewFlags &= ~1;
	}

	SavePlayer(CurrentPlayerIndex);
	for( int index = 0; index < Quest_Count; index++){ // TODO: continue here, add Quest_Count saving
		SaveQuest(index);	
	}
	for( int index = 0; index < PlayersMax_4; index++){		
		SavePortal(index);	
	}

	{
		int* ptr = reinterpret_cast<int*>(TotalSlain);
		for( int i = 0, ie = countof(TotalSlain)/2; i < ie; i++){		
			PutNextHtonl2(*ptr++);
		}
	}
	
	if( Dungeon->genType || Dungeon->isQuest ){
		for( int index = 0; index < Monsters_Max_Count; index++){
			PutNextHtonl(MonsterIndexes[index]);	
		}
		for( int index = 0; index < MonstersCount; index++){	
			SaveMonster(MonsterIndexes[index]);		
		}

		for( int index = 0; index < Missiles_Count; index++){
			PutNextWord(MissileIndexes[index]);
		}
		for( int index = 0; index < Missiles_Count; index++){
			PutNextWord(MissileIndexList[index]);
		}
		for( int index = 0; index < MissileAmount; index++){			
			SaveMissile(MissileIndexes[index]);		
		}

		for( int index = 0; index < MaxObjects_127; index++){			
			PutNextByte((uchar)ObjectActive[index]);		
		}
		for( int index = 0; index < MaxObjects_127; index++){			
			PutNextByte((uchar)ObjectAvailable[index]);
		}
		for( int index = 0; index < ObjectsCount; index++){		
			SaveObject(ObjectActive[index]);	
		}

		PutNextHtonl(LightsCount);
		for( int index = 0; index < Lights_32_Count;	index++){			
			PutNextByte(LightIndexes[index]);		
		}
		for( int index = 0; index < LightsCount; index++ ){			
			SaveObjectLight(LightIndexes[index]);	
		}

		PutNextHtonl(VisionId);
		PutNextHtonl(VisionCount);
		for( int index = 0; index < VisionCount; index++ ){		
			SavePlayerVisibility(index);				
		}
	}

	for( int index = 0; index < MaxItems_255; index++ ){ PutNextByte(ItemActive[index]); }
	for( int index = 0; index < MaxItems_255; index++ ){ PutNextByte(ItemAvailable[index]); }
	for( int index = 0; index < ItemsCount; index++ ){ SaveItemsOnGround(ItemActive[index]); }

	for( int index = 0; index < 128; index++ ){
		CurSaveData++; // backward compatibility with now unused AlreadyDroppedUniqs, can be reused
	}

	for( int col = 0; col < FineMap_112; col++ ){
		for( int row = 0; row < FineMap_112; row++ ){
			PutNextByte( (char) LightMap[ row ][ col ] );
		}
	}

	for( int col = 0; col < FineMap_112; col++ ){
		for( int row = 0; row < FineMap_112; row++ ){
			PutNextByte(FlagMap[ row ][ col ] & ~(CF_1_SPELL_CAST | CF_2_VISIBLE_BY_PLAYER | CF_4_DEAD_PLAYER)); // 1111 1000 обнуляем 3 бита. Что они значат?
		}
	}

	for( int col = 0; col < FineMap_112; col++ ){
		for( int row = 0; row < FineMap_112; row++ ){
			PutNextByte(PlayerMap[ row ][ col ]);
		}
	}

	for( int col = 0; col < FineMap_112; ++col ){
		for( int row = 0; row < FineMap_112; ++row ){
			PutNextByte(ItemMap[ row ][ col ]);
		}
	}

	if( Dungeon->genType || Dungeon->isQuest ){
		for( int col = 0; col < FineMap_112; col++ ){
			for( int row = 0; row < FineMap_112; row++ ){
				PutNextHtonl(MonsterMap[ row ][ col ]);
			}
		}

		for( int col = 0; col < FineMap_112; col++ ){
			for( int row = 0; row < FineMap_112; row++ ){
				PutNextWord(DeathMonstersMap[ row ][ col ]);
			}
		}
		
		for( int col = 0; col < FineMap_112; col++ ){
			for( int row = 0; row < FineMap_112; row++ ){
				PutNextByte(BloodMap[ row ][ col ]);
			}
		}

		for( int col = 0; col < FineMap_112; col++ ){
			for( int row = 0; row < FineMap_112; row++ ){
				PutNextByte(ObjectsMap[ row ][ col ]);
			}
		}

		for( int col = 0; col < FineMap_112; col++ ){
			for( int row = 0; row < FineMap_112; row++ ){
				PutNextByte((char)LightMap[ row ][ col ]);
			}
		}

		for( int col = 0; col < FineMap_112; col++ ){
			for( int row = 0; row < FineMap_112; row++ ){
				PutNextByte((char)StaticLightMap[ row ][ col ]);
			}
		}

		for( int col = 0; col < Map_40; col++ ){
			for( int row = 0; row < Map_40; row++ ){
				PutNextBool((uchar)AutoMap[ row ][ col ]);
			}
		}

		for( int col = 0; col < FineMap_112; col++ ){
			for( int row = 0; row < FineMap_112; row++ ){
				PutNextWord(MissilesMap[ row ][ col ]);
			}
		}
	}
	PutNextHtonl(GriswoldMagicItemCount);
	PutNextHtonl(GriswoldItemsLevelParam);
	for( int index = 0; index < PT_MagicItemsCount; index++ ){
		SaveMagicStoreItem(index);
	}
	PutNextByte(AutomapMode);
	PutNextHtonl(AutomapZoomFactor);

	int saveSize = CalcEncodeDstBytes(CurSaveData - (char*)ptrSaveData);
	if( saveSize > sizeof(SaveBuffer_Dungeon) ) TerminateWithError( "Save buffer size exceeded by %i bytes", saveSize - sizeof(SaveBuffer_Dungeon) );
	WriteSaveFile(SaveFile_Game, ptrSaveData, CurSaveData - (char*)ptrSaveData, saveSize);
	gbValidSaveFile = true;
	MoveTempSavesToPermanent();
	UpdatePlayerFile();
}

//----- (0042DAB8) --------------------------------------------------------
void __fastcall PutNextByte(char value)
{
	*CurSaveData++ = value;
}

void __fastcall PutNextWord(ushort value)
{
	char* byteArray = (char*)&value;
	*CurSaveData++ = byteArray[1];
	*CurSaveData++ = byteArray[0];
}

//----- (0042DAC6) --------------------------------------------------------
void __fastcall PutNextHtonl(uint value)
{
	char* byteArray = (char*)&value;
	*CurSaveData++ = byteArray[3];
	*CurSaveData++ = byteArray[2];
	*CurSaveData++ = byteArray[1];
	*CurSaveData++ = byteArray[0];
}

//----- (0042DB0D) --------------------------------------------------------
void __fastcall PutNextHtonl2(int value)
{
	char* byteArray = (char*)&value;
	*CurSaveData++ = byteArray[3];
	*CurSaveData++ = byteArray[2];
	*CurSaveData++ = byteArray[1];
	*CurSaveData++ = byteArray[0];
}

//----- (0042DB54) --------------------------------------------------------
void __fastcall PutNextBool(int value)
{
	*CurSaveData++ = value ? 1 : 0;
}

//----- (0042DB6C) --------------------------------------------------------
void __fastcall SavePlayer(int playerIndex)
{
	WriteSaveData( &Players[playerIndex], offsetof( Player, Player::StayAnimCel ) );
	WriteSaveData( &Players[playerIndex].goldFind, sizeof(Player) - offsetof(Player, Player::goldFind) );
}

//----- (0042DB96) --------------------------------------------------------
void __fastcall SaveMonster(int monsterIndex)
{
	WriteSaveData( &Monsters[monsterIndex], offsetof(Monster, Monster::Name) );
}

//----- (0042DBC0) --------------------------------------------------------
void __fastcall SaveMissile(int missileIndex)
{
	WriteSaveData( &Missiles[missileIndex], sizeof(Missile) );
}

//----- (0042DBEA) --------------------------------------------------------
void __fastcall SaveObject(int objectIndex)
{
	WriteSaveData( &Objects[objectIndex], sizeof(Object));
}

//----- (0042DC0C) --------------------------------------------------------
void __fastcall SaveItemsOnGround(int itemOnGroundIndex)
{
	WriteSaveData( &Items[itemOnGroundIndex], sizeof(Item));
}

//----- (0042DC36) --------------------------------------------------------
void __fastcall SaveMagicStoreItem(int magicStoreItemIndex)
{
	WriteSaveData( &MagicItemsStoreArray[magicStoreItemIndex], sizeof(Item));
}

//----- (0042DC60) --------------------------------------------------------
void __fastcall SaveQuest(int questIndex)
{
	WriteSaveData(&Quests[questIndex], sizeof(Quest));
	PutNextHtonl(Dungeon.returnRow);
	PutNextHtonl(Dungeon.returnCol);
	PutNextHtonl(Dungeon.returnLvl);
	PutNextHtonl(DiabloQuestTimer);
}

//----- (0042DCB8) --------------------------------------------------------
void __fastcall SaveObjectLight(int objectLightIndex)
{
	WriteSaveData( &LightList[objectLightIndex], sizeof(Light));
}

//----- (0042DCDA) --------------------------------------------------------
void __fastcall SavePlayerVisibility(int playerVisibilityIndex)
{
	WriteSaveData( &VisionList[playerVisibilityIndex], sizeof(Light));
}

//----- (0042DCFC) --------------------------------------------------------
void __fastcall SavePortal(int entryPointIndex)
{
	WriteSaveData( &Portals[entryPointIndex], sizeof(Portal));
}

//----- (0042DD1F) --------------------------------------------------------
void SaveLevel()
{
	char* ptrSaveData = (char*) SaveBuffer_Dungeon;
	CurSaveData = ptrSaveData;
	SaveVersion = CurSaveVersion; // for buffer save/load 
	PutNextHtonl(CurSaveVersion); // SaveVersion for map
	if( Dungeon->genType || Dungeon->isQuest ){
		for( int col = 0; col < FineMap_112; col++ ){
			for( int row = 0; row < FineMap_112; row++ ){
				PutNextWord(DeathMonstersMap[ row ][ col ]);
			}
		}
		for( int col = 0; col < FineMap_112; col++ ){
			for( int row = 0; row < FineMap_112; row++ ){
				PutNextByte(BloodMap[ row ][ col ]);
			}
		}
	}
	PutNextHtonl(MonstersCount);
	PutNextHtonl(ItemsCount);
	PutNextHtonl(ObjectsCount);
	if( Dungeon->genType || Dungeon->isQuest ){
		
		for( int monsterIndexIndex = 0; monsterIndexIndex < Monsters_Max_Count; monsterIndexIndex++ ){
			PutNextHtonl(MonsterIndexes[ monsterIndexIndex ]);
		}

		for( int monsterIndexIndex = 0; monsterIndexIndex < MonstersCount; monsterIndexIndex++ ){
			SaveMonster(MonsterIndexes[ monsterIndexIndex ]);
		}

		for( int objectIndexIndex = 0; objectIndexIndex < MaxObjects_127; objectIndexIndex++ ){
			PutNextByte(ObjectActive[ objectIndexIndex ]);
		}

		for( int i = 0; i < MaxObjects_127; i++ ){
			PutNextByte(ObjectAvailable[ i ]);
		}

		for( int objectIndexIndex = 0; objectIndexIndex < ObjectsCount; objectIndexIndex++ ){
			SaveObject(ObjectActive[ objectIndexIndex ]);
		}
	}

	for( int i = 0; i < MaxItems_255; i++ ){ PutNextByte(ItemActive[ i ]); }
	for( int i = 0; i < MaxItems_255; i++ ){ PutNextByte(ItemAvailable[ i ]); }
	for( int i = 0; i < ItemsCount; i++ ){ SaveItemsOnGround( ItemActive[ i ] ); }

	for( int col = 0; col < FineMap_112; col++ ){
		for( int row = 0; row < FineMap_112; row++ ){
			PutNextByte(FlagMap[ row ][ col ] & ~(CF_1_SPELL_CAST | CF_2_VISIBLE_BY_PLAYER | CF_4_DEAD_PLAYER));
		}
	}

	for( int col = 0; col < FineMap_112; col++ ){
		for( int row = 0; row < FineMap_112; row++ ){
			PutNextByte(ItemMap[ row ][ col ]);
		}
	}

	if( Dungeon->genType || Dungeon->isQuest ){

		for( int col = 0; col < FineMap_112; col++ ){
			for( int row = 0; row < FineMap_112; row++ ){
				PutNextHtonl(MonsterMap[ row ][ col ]);
			}
		}

		for( int col = 0; col < FineMap_112; col++ ){
			for( int row = 0; row < FineMap_112; row++ ){
				PutNextByte(ObjectsMap[ row ][ col ]);
			}
		}

		for( int col = 0; col < FineMap_112; col++ ){
			for( int row = 0; row < FineMap_112; row++ ){
				PutNextByte((char)LightMap[ row ][ col ]);
			}
		}

		for( int col = 0; col < FineMap_112; col++ ){
			for( int row = 0; row < FineMap_112; row++ ){
				PutNextByte((char)StaticLightMap[ row ][ col ]);
			}
		}

		for( int col = 0; col < Map_40; col++ ){
			for( int row = 0; row < Map_40; row++ ){
				PutNextBool((uchar)AutoMap[ row ][ col ]);
			}
		}

		for( int col = 0; col < FineMap_112; col++ ){
			for( int row = 0; row < FineMap_112; row++ ){
				PutNextWord(MissilesMap[ row ][ col ]);
			}
		}
	}

	char decodeKey[MAX_PATH];
	CreateSaveLevelName(decodeKey);
	int saveSize = CalcEncodeDstBytes(CurSaveData - ptrSaveData);
	if( saveSize > sizeof(SaveBuffer_Dungeon) ) TerminateWithError( "Save buffer size exceeded by %i bytes", saveSize - sizeof(SaveBuffer_Dungeon) );
	WriteSaveFile(decodeKey, (uchar*) ptrSaveData, CurSaveData - ptrSaveData, saveSize);
	CurSaveData = 0;
	Player& player = Players[CurrentPlayerIndex];
	if( Dungeon->isQuest ){
		player.dungeonVisited[(DUNGEON)Dungeon] = 1; // SPQuestsLevelVisitDataArray
	}else{
		player.dungeonVisited[(DUNGEON)Dungeon] = 1;
	}
}

//----- (0042E007) --------------------------------------------------------
void LoadLevel()
{
	char fileName[MAX_PATH];
	CreateLoadLevelName(fileName); // can not version load level name, SaveVersion loads later
	uint loadedSize;
	char* saveFileData = (char*)ReadSaveFile(fileName, &loadedSize, 0);
	CurSaveData = saveFileData;
	SaveVersion = GetNextHtonl();
	if( SaveVersion < 20 ){ // for old save version (< 20) without map versioning
		SaveVersion = 19;
		CurSaveData -= 4;
	}
	if( Dungeon->genType || Dungeon->isQuest ){
		for( int col = 0; col < FineMap_112; col++ ){
			for( int row = 0; row < FineMap_112; row++ ){
				DeathMonstersMap[ row ][ col ] = GetNextWord();
			}
		}
		SyncUniqDead();
		for( int col = 0; col < FineMap_112; col++ ){
			for( int row = 0; row < FineMap_112; row++ ){
				BloodMap[ row ][ col ] = GetNextByte();
			}
		}
	}
	MonstersCount = GetNextHtonl();
	ItemsCount = GetNextHtonl();
	ObjectsCount = GetNextHtonl();

	if( Dungeon->genType || Dungeon->isQuest ){
		// Load monster block
		for( int index = 0; index < Monsters_Max_Count; index++) MonsterIndexes[index] = GetNextHtonl();
		for( int index = 0; index < MonstersCount; index++) LoadMonster(MonsterIndexes[index]);
		SetBossLightActive();

		// Load object block
		for( int index = 0; index < MaxObjects_127; index++) ObjectActive[index] = GetNextByte();		
		for( int index = 0; index < MaxObjects_127; index++) ObjectAvailable[index] = GetNextByte();
		for( int index = 0; index < ObjectsCount; index++) LoadObject(ObjectActive[index]);
		for( int index = 0; index < ObjectsCount; index++) SetDunTileForObject(ObjectActive[index]);
	}

	// Load item block
	LoadItemsActive();

	// Load map info
	Player& player = Players[CurrentPlayerIndex];
	for( int col = 0; col < FineMap_112; col++ ){
		for( int row = 0; row < FineMap_112; row++ ){
			FlagMap[ row ][ col ] = GetNextByte();
			if (FlagMap[row][col] & CF_64_VISIBLE_BY_CURSOR){
				if (/*(abs(row - player.Row) > player.LightRadius || abs(col - player.Col) > player.LightRadius) &&*/ !CheckCastInSight(player.Row, player.Col, row, col)){
					FlagMap[row][col] &= ~CF_64_VISIBLE_BY_CURSOR;
				}
			}
		}
	}
	LoadItemMap();

	if( Dungeon->genType || Dungeon->isQuest ){
		for( int col = 0; col < FineMap_112; col++ ){
			for( int row = 0; row < FineMap_112; row++ ){
				MonsterMap[ row ][ col ] = GetNextHtonl();
			}
		}
		for( int col = 0; col < FineMap_112; col++ ){
			for( int row = 0; row < FineMap_112; row++ ){
				ObjectsMap[ row ][ col ] = GetNextByte();
			}
		}
		for( int col = 0; col < FineMap_112; col++ ){
			for( int row = 0; row < FineMap_112; row++ ){
				LightMap[ row ][ col ] = GetNextByte();
			}
		}
		for( int col = 0; col < FineMap_112; col++ ){
			for( int row = 0; row < FineMap_112; row++ ){
				StaticLightMap[ row ][ col ] = GetNextByte();
			}
		}
		for( int col = 0; col < Map_40; col++ ){
			for( int row = 0; row < Map_40; row++ ){
				AutoMap[ row ][ col ] = GetNextBool();
			}
		}
		for( int col = 0; col < FineMap_112; col++ ){
			for( int row = 0; row < FineMap_112; row++ ){
				MissilesMap[ row ][ col ] = GetNextWord(); // в оригинале 0
			}
		}
	}
	
	for( int r = 0; r < 112; r++ ){ // removes light leftovers from warps
		for( int c = 0; c < 112; c++ ){
			LightMap[r][c] = StaticLightMap[r][c];
		}
	}

	// Misc sync routines
	SyncAutomap();
	ResyncQuests();
	SyncPortals();
	
	// player lighting needs to be reset because players enter level at different
	// location than where they leave
	NeedLightRecalc = true;
	for( int playerIndex = 0; playerIndex < PlayersMax_4; playerIndex++ ){
		Player& player = Players[playerIndex];
		if( player.IsExists && Dungeon == player.dungeon && player.LightIndex >= 0 ){
			LightList[player.LightIndex].unflag = 1;
		}
	}
	FreeMem(saveFileData);
	CurSaveData = 0;
}
