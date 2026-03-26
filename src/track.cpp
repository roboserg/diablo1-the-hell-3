#include "stdafx.h"

bool sgbIsScrolling;
i64 sgdwLastWalk;
bool sgbIsWalking;

//----- (00477A95) --------------------------------------------------------
void track_process()
{
	const CObjectUnderCursor& top = Cur;
	const Player& player = Players[CurrentPlayerIndex];
	if( sgbIsWalking && In112(top.Row, top.Col) ){
		if( player.CurAnimFrameCount > 6 || player.CurAction == PCA_0_STAND ){
			if( top.Row != player.TargetRow || top.Col != player.TargetCol ){
				i64 newTick = GetTickCountTh(); // перехватываем вызов
				if( newTick - sgdwLastWalk >= 300_ms ){
					sgdwLastWalk = newTick;
                    NetSendCmdLoc( PRIORITY_LOW, CMD_1_WALKXY, top.Row, top.Col );
					sgbIsScrolling = true;
				}
			}
		}
	}
}

//----- (00477B33) -------------------------------------------------------- net
void track_repeat_walk( bool rep)
{
	if( sgbIsWalking != rep ){
		sgbIsWalking = rep;
		if( rep ){
			sgbIsScrolling = false;
			sgdwLastWalk = GetTickCountTh() - (MAX_FPS / ENGINE_FPS); // 20 fps // перехватываем вызов
            NetSendCmdLoc( PRIORITY_LOW, CMD_1_WALKXY, Cur.Row, Cur.Col );
		}else{
		    sgbIsScrolling = false;
		}
	}
}

//----- (00477B7F) --------------------------------------------------------
bool track_isscrolling()
{
	return sgbIsScrolling;
}
