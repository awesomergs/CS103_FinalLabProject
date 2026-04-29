#pragma once
#include <string>

enum class Color { Red, Yellow, Green, Blue, Wild };

inline std::string colorName(Color c) {
    switch (c) {
        case Color::Red:    return "🔴";
        case Color::Yellow: return "🟡";
        case Color::Green:  return "🟢";
        case Color::Blue:   return "🔵";
        default:            return "Wild";
    }
}

// what happens to the next player after a card is played
struct TurnEffect {
    bool skipNext = false;
    int  forceDraw = 0;
};

class Card {
public:
    Color       color;
    std::string value;

    Card(Color c, const std::string& v) : color(c), value(v) {}
    virtual ~Card() = default;

    virtual std::string display() const;
    bool isPlayable(Color activeColor, const Card* top) const;
    virtual TurnEffect applyEffect() = 0;
};

class NumberCard : public Card {
public:
    NumberCard(Color c, const std::string& v) : Card(c, v) {}
    TurnEffect applyEffect() override { return {}; }
};

class SkipCard : public Card {
public:
    SkipCard(Color c) : Card(c, "Skip") {}
    TurnEffect applyEffect() override { return {true, 0}; }
};

// with 2 players, reverse just acts like a skip
class ReverseCard : public Card {
public:
    ReverseCard(Color c) : Card(c, "Reverse") {}
    TurnEffect applyEffect() override { return {true, 0}; }
};

class DrawTwoCard : public Card {
public:
    DrawTwoCard(Color c) : Card(c, "Draw Two") {}
    TurnEffect applyEffect() override { return {true, 2}; }
};

class WildCard : public Card {
public:
    WildCard() : Card(Color::Wild, "Wild") {}
    TurnEffect applyEffect() override { return {}; }
};

class WildDrawFourCard : public Card {
public:
    WildDrawFourCard() : Card(Color::Wild, "Wild Draw Four") {}
    TurnEffect applyEffect() override { return {true, 4}; }
};
