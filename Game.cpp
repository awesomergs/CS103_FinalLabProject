#include "Game.h"
#include <iostream>
#include <limits>

Game::Game() : current(0), activeColor(Color::Red) {
    for (int i = 0; i < 7; ++i) {
        hands[0].addCard(deck.draw());
        hands[1].addCard(deck.draw());
    }
    // keep flipping until we get a non-wild start card
    Card* startCard;
    do {
        startCard = deck.draw();
        if (startCard->color == Color::Wild) {
            deck.buryCard(startCard);
            startCard = nullptr;
        }
    } while (!startCard);
    activeColor = startCard->color;
    deck.discard(startCard);
}

Game::~Game() {
    for (auto& h : hands)
        for (Card* c : h.cards)
            delete c;
}

Color Game::chooseColor() const {
    std::cout << "Pick a color: 0=🔴  1=🟡  2=🟢  3=🔵\n> ";
    int ch;
    while (!(std::cin >> ch) || ch < 0 || ch > 3) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "> ";
    }
    Color opts[] = { Color::Red, Color::Yellow, Color::Green, Color::Blue };
    return opts[ch];
}

// forces the other player to draw and notifies them if they're skipped
void Game::handleFallout(const TurnEffect& effect) {
    int other = 1 - current;
    for (int i = 0; i < effect.forceDraw; ++i) {
        Card* c = deck.draw();
        if (c) hands[other].addCard(c);
    }
    if (effect.skipNext)
        std::cout << "Player " << (other + 1) << " is skipped.\n";
}

bool Game::hasPlayable(const Hand& h) const {
    const Card* top = deck.peekTop();
    for (Card* c : h.cards)
        if (c->isPlayable(activeColor, top)) return true;
    return false;
}

static int readInt() {
    int n;
    while (!(std::cin >> n)) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }
    return n;
}

void Game::run() {
    std::cout << "=== UNO -- 2 Player ===\n";

    while (true) {
        const Card* top = deck.peekTop();
        std::cout << "\n--- Player " << (current + 1) << "'s turn ---\n";
        std::cout << "Discard: " << top->display();
        if (top->color == Color::Wild)
            std::cout << " (active: " << colorName(activeColor) << ")";
        std::cout << "\nHand:\n";
        hands[current].display(activeColor);

        TurnEffect effect;
        bool skipTurn = false;

        if (hasPlayable(hands[current])) {
            int idx;
            while (true) {
                std::cout << "Play card [0-" << (int)hands[current].cards.size() - 1 << "]: ";
                idx = readInt();
                if (idx < 0 || idx >= (int)hands[current].cards.size()) {
                    std::cout << "Out of range.\n";
                    continue;
                }
                if (!hands[current].cards[idx]->isPlayable(activeColor, deck.peekTop())) {
                    std::cout << "That card doesn't play here.\n";
                    continue;
                }
                break;
            }
            Card* c = hands[current].removeCard(idx);
            std::cout << "Played: " << c->display() << "\n";
            if (c->color == Color::Wild)
                activeColor = chooseColor();
            else
                activeColor = c->color;
            effect = c->applyEffect();
            deck.discard(c);
        } else {
            std::cout << "No playable cards. Drawing...\n";
            Card* drawn = deck.draw();
            if (!drawn) {
                std::cout << "Deck is empty, nothing to draw.\n";
            } else {
                std::cout << "Drew: " << drawn->display() << "\n";
                if (drawn->isPlayable(activeColor, deck.peekTop())) {
                    std::cout << "It's playable! Play it? 1=yes  0=keep: ";
                    if (readInt() == 1) {
                        std::cout << "Played: " << drawn->display() << "\n";
                        if (drawn->color == Color::Wild)
                            activeColor = chooseColor();
                        else
                            activeColor = drawn->color;
                        effect = drawn->applyEffect();
                        deck.discard(drawn);
                    } else {
                        hands[current].addCard(drawn);
                    }
                } else {
                    hands[current].addCard(drawn);
                }
            }
        }

        if (hands[current].isEmpty()) {
            std::cout << "Player " << (current + 1) << " wins! UNO!\n";
            return;
        }

        handleFallout(effect);
        if (effect.skipNext) skipTurn = true;

        // skipTurn means the current player goes again
        if (!skipTurn)
            current = 1 - current;
    }
}
