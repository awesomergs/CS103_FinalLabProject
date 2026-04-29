#include "Deck.h"
#include <iostream>
#include <random>

Deck::Deck() {
    Color colors[] = { Color::Red, Color::Yellow, Color::Green, Color::Blue };
    for (Color c : colors) {
        drawPile.push_back(new NumberCard(c, "0"));
        for (int n = 1; n <= 9; ++n) {
            std::string s = std::to_string(n);
            drawPile.push_back(new NumberCard(c, s));
            drawPile.push_back(new NumberCard(c, s));
        }
        for (int i = 0; i < 2; ++i) {
            drawPile.push_back(new SkipCard(c));
            drawPile.push_back(new ReverseCard(c));
            drawPile.push_back(new DrawTwoCard(c));
        }
    }
    for (int i = 0; i < 4; ++i) {
        drawPile.push_back(new WildCard());
        drawPile.push_back(new WildDrawFourCard());
    }
    shuffle();
}

Deck::~Deck() {
    for (Card* c : drawPile) delete c;
    for (Card* c : slagPile) delete c;
}

void Deck::shuffle() {
    // fisher-yates, back to front
    static std::mt19937 rng(std::random_device{}());
    for (int i = (int)drawPile.size() - 1; i > 0; --i) {
        std::uniform_int_distribution<int> dist(0, i);
        std::swap(drawPile[i], drawPile[dist(rng)]);
    }
}

void Deck::reshuffleDiscard() {
    if (slagPile.size() <= 1) return;
    Card* top = slagPile.back();
    slagPile.pop_back();
    drawPile = std::move(slagPile);
    slagPile.clear();
    slagPile.push_back(top);
    shuffle();
    std::cout << "(Reshuffled discard pile into draw pile)\n";
}

Card* Deck::draw() {
    if (drawPile.empty()) reshuffleDiscard();
    if (drawPile.empty()) return nullptr;
    Card* c = drawPile.back();
    drawPile.pop_back();
    return c;
}

void Deck::discard(Card* c) {
    slagPile.push_back(c);
}

void Deck::buryCard(Card* c) {
    drawPile.insert(drawPile.begin(), c);
}

const Card* Deck::peekTop() const {
    if (slagPile.empty()) return nullptr;
    return slagPile.back();
}

Card* Hand::removeCard(int i) {
    Card* c = cards[i];
    cards.erase(cards.begin() + i);
    return c;
}

void Hand::display(Color activeColor) const {
    for (int i = 0; i < (int)cards.size(); ++i) {
        if (cards[i]->color == Color::Wild)
            std::cout << "  [" << i << "] " << cards[i]->value << " (active: " << colorName(activeColor) << ")\n";
        else
            std::cout << "  [" << i << "] " << cards[i]->display() << "\n";
    }
}
