#pragma once
#include <string>
#include "Deck.h"

class Game {
    Deck        deck;
    Hand        hands[2];
    int         current;
    Color       activeColor;  // tracked separately since wilds have no built-in color
    std::string playerNames[2];

    Color chooseColor() const;
    void  handleFallout(const TurnEffect& effect);  // applies skip/draw penalties after a play
    bool  hasPlayable(const Hand& h) const;

public:
    Game();
    ~Game();
    void run();
};
