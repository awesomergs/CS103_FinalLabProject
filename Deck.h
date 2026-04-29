#pragma once
#include <vector>
#include "Card.h"

class Hand {
public:
    std::vector<Card*> cards;

    void   addCard(Card* c) { cards.push_back(c); }
    Card*  removeCard(int i);
    bool   isEmpty() const { return cards.empty(); }
    void   display(Color activeColor) const;
};

class Deck {
    std::vector<Card*> drawPile;
    std::vector<Card*> slagPile;  // discard pile

    void shuffle();
    void reshuffleDiscard();

public:
    Deck();
    ~Deck();

    Card*       draw();
    void        discard(Card* c);
    void        buryCard(Card* c);   // stashes card at the bottom of the draw pile
    const Card* peekTop() const;
    bool        isEmpty() const { return drawPile.empty(); }
    int         size()    const { return (int)drawPile.size(); }
};
