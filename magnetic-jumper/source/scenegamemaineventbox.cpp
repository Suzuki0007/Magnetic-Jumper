#include "scenegamemain.h"
#include "Player.h"
#include "gamemain.h"

void SceneGameMain::ProcessEventBox()
{
    // イベントボックスに入っているか？（キャラ基点x,yとイベントボックスの当たり判定で判定）
    int inEventBox = 0;
    for(int e = 0; e < _mapData->GetEventBoxNum(); e++)
    {
        MapData::EVENTBOX eb = _mapData->GetEventBox(e);//
        if(eb.x < _player->GetX() && _player->GetX() < eb.x + eb.w
            && _player != nullptr
            && eb.y < _player->GetY() && _player->GetY() < eb.y + eb.h)
        {
            // イベントボックスに入っている
            if(_mapData->GetEventBoxEnable(e) == 0)
            {
                continue;	// 無効ならスルー

            }

            inEventBox = 1;
            if(_event_box_id != e)
            {	// イベントボックスは変わったか？
                _event_box_id = e;		// 今のイベントボックスIDを保存
                switch(eb.type)
                {
                case 0:
                {
                    _event_flag = true; // イベント発生フラグ
                    _event_cnt = _event_cnt_max; // イベント時間
                    _voice1->Play(); // ボイス再生
                    _mapData->SetEventBoxEnable(_event_box_id, 0);
                    eb.type++;
                    break;
                }
                case 1:
                {
                    _event_flag = true; // イベント発生フラグ
                    _event_cnt = _event_cnt_max; // イベント時間
                    _voice2->Play(); // ボイス再生
                    _mapData->SetEventBoxEnable(_event_box_id, 0);
                    eb.type++;
                    break;
                }
                case 2:
                {
                    _event_flag = true; // イベント発生フラグ
                    _event_cnt = _event_cnt_max; // イベント時間
                    _voice3->Play(); // ボイス再生
                    _mapData->SetEventBoxEnable(_event_box_id, 0);
                    eb.type++;
                    break;
                }
                case 3:
                {
                    _event_flag = true; // イベント発生フラグ
                    _event_cnt = _event_cnt_max; // イベント時間
                    _voice4->Play(); // ボイス再生
                    _mapData->SetEventBoxEnable(_event_box_id, 0);
                    eb.type++;
                    break;
                }
                case 4:
                {
                    _event_flag = true; // イベント発生フラグ
                    _event_cnt = _event_cnt_max; // イベント時間
                    _voice5->Play(); // ボイス再生
                    _mapData->SetEventBoxEnable(_event_box_id, 0);
                    eb.type++;
                    break;
                }
                case 5:
                {
                    _event_flag = true; // イベント発生フラグ
                    _event_cnt = _event_cnt_max; // イベント時間
                    _voice6->Play(); // ボイス再生
                    _mapData->SetEventBoxEnable(_event_box_id, 0);
                    eb.type++;
                    break;
                }
                case 6:
                {
                    _event_flag = true; // イベント発生フラグ
                    _event_cnt = _event_cnt_max; // イベント時間
                    _voice7->Play(); // ボイス再生
                    _mapData->SetEventBoxEnable(_event_box_id, 0);
                    eb.type++;
                    break;
                }
                case 7:
                {
                    _event_flag = true; // イベント発生フラグ
                    _event_cnt = _event_cnt_max; // イベント時間
                    _voice8->Play(); // ボイス再生
                    _mapData->SetEventBoxEnable(_event_box_id, 0);
                    eb.type++;
                    break;
                }
                case 8:
                {
                    _event_flag = true; // イベント発生フラグ
                    _event_cnt = _event_cnt_max; // イベント時間
                    _voice9->Play(); // ボイス再生
                    _mapData->SetEventBoxEnable(_event_box_id, 0);
                    eb.type++;
                    break;
                }
                case 9:
                {
                    _event_flag = true; // イベント発生フラグ
                    _event_cnt = _event_cnt_max; // イベント時間
                    _mapData->SetEventBoxEnable(_event_box_id, 0);
                    break;
                }
                case 20:
                {
                    _event_flag = true; // イベント発生フラグ
                    _event_cnt = _event_cnt_max; // イベント時間
                    if(_event20se) _event20se->Play(); // SE再生
                    _mapData->SetEventBoxEnable(_event_box_id, 0);
                    break;
                }
                case 21:
                {
                    _event_flag = true; // イベント発生フラグ
                    _event_cnt = _event_cnt_max; // イベント時間
                    if(_event20se) _event20se->Play(); // SE再生
                    _mapData->SetEventBoxEnable(_event_box_id, 0);
                    break;
                }
                case 22:
                {
                    _event_flag = true; // イベント発生フラグ
                    _event_cnt = _event_cnt_max; // イベント時間
                    if(_event20se) _event20se->Play(); // SE再生
                    _mapData->SetEventBoxEnable(_event_box_id, 0);
                    break;
                }
                case 23:
                {
                    _event_flag = true; // イベント発生フラグ
                    _event_cnt = _event_cnt_max; // イベント時間
                    if(_event20se) _event20se->Play(); // SE再生
                    _mapData->SetEventBoxEnable(_event_box_id, 0);
                    break;
                }
                }
            }
        }
    }

    // case 20, case 21, case 22, case 23 のイベント画像はジャンプボタンで消す
    if(_event_flag == true)
    {
        int eventType = 0;
        if(_event_box_id >= 0 && _event_box_id < _mapData->GetEventBoxNum())
        {
            MapData::EVENTBOX eb = _mapData->GetEventBox(_event_box_id);
            eventType = eb.type;
        }
        if(eventType == 20 || eventType == 21 || eventType == 22 || eventType == 23)
        {
            if(gPad._trg & PAD_INPUT_2)
            {
                _event_flag = false;
            }
        }
        else
        {
            _event_cnt--;
            if(_event_cnt <= 0)
            {
                _event_flag = false; // イベント終了
            }
        }
    }
}

// イベントボックス描画処理
void SceneGameMain::DrawEventBox()
{
    // イベントボックスに入っているか？（キャラ基点x,yとイベントボックスの当たり判定で判定）
    if(_event_flag == true)
    {
        int eventType = 0;
        // 優先：Process() で設定している現在のイベントボックスIDが有効ならそれを使う
        if(_event_box_id >= 0 && _event_box_id < _mapData->GetEventBoxNum())
        {
            MapData::EVENTBOX eb = _mapData->GetEventBox(_event_box_id);
            eventType = eb.type;
        }
        else
        {
            // フォールバック：プレイヤー位置から見つける（従来の挙動）
            for(int e = 0; e < _mapData->GetEventBoxNum(); e++)
            {
                MapData::EVENTBOX eb = _mapData->GetEventBox(e);
                // NULLチェックを追加
                if(_player != nullptr &&
                    eb.x < _player->GetX() && _player->GetX() < eb.x + eb.w
                    && eb.y < _player->GetY() && _player->GetY() < eb.y + eb.h)
                {
                    eventType = eb.type;
                    _event_box_id = e; // 見つかったらIDを更新しておく
                    break;
                }
            }
        }

        switch(eventType)
        {
        case 0:
        {
            DrawGraph(100, 800, _CGevent0, TRUE);// イベントボックス画像
            eventType++;
            break;
        }
        case 1:
        {
            DrawGraph(100, 800, _CGevent1, TRUE);// イベントボックス画像
            eventType++;
            break;
        }
        case 2:
        {
            DrawGraph(100, 800, _CGevent2, TRUE);// イベントボックス画像
            eventType++;
            break;
        }
        case 3:
        {
            DrawGraph(100, 800, _CGevent3, TRUE);// イベントボックス画像
            eventType++;
            break;
        }
        case 4:
        {
            DrawGraph(100, 800, _CGevent4, TRUE);// イベントボックス画像
            eventType++;
            break;
        }
        case 5:
        {
            DrawGraph(100, 800, _CGevent5, TRUE);// イベントボックス画像
            eventType++;
            break;
        }
        case 6:
        {
            DrawGraph(100, 800, _CGevent6, TRUE);// イベントボックス画像
            eventType++;
            break;
        }
        case 7:
        {
            DrawGraph(100, 800, _CGevent7, TRUE);// イベントボックス画像
            eventType++;
            break;
        }
        case 8:
        {
            DrawGraph(100, 800, _CGevent8, TRUE);// イベントボックス画像
            eventType++;
            break;
        }
        case 9:
        {
            DrawGraph(1150, 800, _CGevent9, TRUE);// イベントボックス画像
            break;
        }
        case 20:
        {
            DrawGraph(1440, 800, _CGevent20, TRUE);// イベントボックス画像（ボス前）
            break;
        }
        case 21:
        {
            DrawGraph(1440, 800, _CGevent21, TRUE);// イベントボックス画像（case21）
            break;
        }
        case 22:
        {
            DrawGraph(1150, 800, _CGevent22, TRUE);// イベントボックス画像（case22）
            break;
        }
        case 23:
        {
            DrawGraph(1150, 800, _CGevent23, TRUE);// イベントボックス画像（case23）
            break;
        }
        }
    }
}