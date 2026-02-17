#include "GameModel.h"

void GameModel::addCard(std::unique_ptr<CardModel> card) {
    _cards.push_back(std::move(card));
}

CardModel* GameModel::getCardById(int id) {
    for (auto& card : _cards) {
        if (card->getId() == id) return card.get();
    }
    return nullptr;
}