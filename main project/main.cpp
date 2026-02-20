#ifdef main
#undef main
#endif
#include <iostream>
#include <vector>
#include <string>
#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>
using namespace std;

enum class BlockType {
Move,
    Turn,
    GoTo,
    Show,
    Hide,
    Wait,
    Repeat,
};

struct Block {
BlockType type;
     vector<int> parameters;
};

struct Sprite {
    string name = "Cat";
    int x = 0;
    int y = 0;
    int direction = 90;
    int size = 100;
    bool visible = true;
};


void executeBlock(const Block& block, Sprite& sprite) {
    switch (block.type) {
        case BlockType::Move: {
            int steps = block.parameters[0];
            sprite.x += steps;
            cout << sprite.name << " moved to x=" << sprite.x << endl;
            break;
        }
        case BlockType::Show:
            sprite.visible = true;
            cout << sprite.name << " is now visible" << endl;
            break;
        case BlockType::Hide:
            sprite.visible = false;
            cout << sprite.name << " is now hidden" << endl;
            break;
        default:
            cout << "Unknown block type!" << endl;
    }
}

int main(int argc, char* argv[]) {  // <-- این مهمه
    Sprite mySprite;
    mySprite.name = "GigaChad";

    vector<Block> program = {
        {BlockType::Move, {50}},
        {BlockType::Show, {}},
        {BlockType::Move, {30}},
        {BlockType::Hide, {}}
    };

    cout << "Starting program..." << endl;
    for (const auto& block : program) {
        executeBlock(block, mySprite);
    }

    cout << "Program finished!" << endl;
    return 0;
}