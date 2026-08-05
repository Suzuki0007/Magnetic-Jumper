#pragma once
#include <vector>
#include <string>

namespace tiled 
{
    class TiledObject 
    {
    public:
        TiledObject()
        {
            width = 0; height = 0; x = 0; y = 0; className = ""; arrow = 0; name = ""; visible = true;
            type = 0; EventType = 0; text = "";
        }
        virtual ~TiledObject() {}

        int x, y;
        int width;
        int height;
        std::string className;
        std::string name;


        // カスタムプロパティ
        int arrow;
        // イベントボックス用
        int type;
        std::string text;
        bool visible;
        int EventType;            // イベントの種類

    };
}
