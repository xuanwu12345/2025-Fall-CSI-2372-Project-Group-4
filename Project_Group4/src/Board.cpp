#include "Board.h"

/**
 * @brief Constructs the board by drawing 24 cards from the CardDeck (skipping the center C3).
 * @param cardDeck Reference to the CardDeck used to initialize the board.
 * @throw NoMoreCards if the CardDeck does not contain enough cards.
 */
Board::Board(CardDeck &cardDeck)
{
    for (int l = 0; l < 5; ++l)
    {
        Letter letter = static_cast<Letter>(l);
        for (int n = 0; n < 5; ++n)
        {
            Number number = static_cast<Number>(n);
            if (isCenterPosition(letter, number))
                continue;

            Card *card = cardDeck.getNext();
            if (!card)
            {
                throw NoMoreCards("Insufficient cards to create board");
            }

            cardPositions[{letter, number}] = {card, false};
        }
    }
}

/**
 * @brief Checks if the card at the given position is face up.
 * @param l The row identifier (Letter A–E).
 * @param n The column identifier (Number 1–5).
 * @return True if the card is face up, false otherwise.
 * @throw OutOfRange if the position is invalid.
 */
bool Board::isFaceUp(const Letter &l, const Number &n) const
{
    validatePosition(l, n);
    auto it = cardPositions.find({l, n});
    return it != cardPositions.end() ? it->second.second : false;
}

/**
 * @brief Turns the card at the given position face up.
 * @param l The row identifier (Letter A–E).
 * @param n The column identifier (Number 1–5).
 * @return True if the card was successfully turned face up, false if it was already face up.
 * @throw OutOfRange if the position is invalid.
 */
bool Board::turnFaceUp(const Letter &l, const Number &n)
{
    validatePosition(l, n);
    auto it = cardPositions.find({l, n});
    if (it == cardPositions.end())
        return false;

    if (it->second.second)
        return false;
    it->second.second = true;
    it->second.first->isFaceUp = true;
    return true;
}

/**
 * @brief Turns the card at the given position face down.
 * @param l The row identifier (Letter A–E).
 * @param n The column identifier (Number 1–5).
 * @return True if the card was successfully turned face down, false if it was already face down.
 * @throw OutOfRange if the position is invalid.
 */
bool Board::turnFaceDown(const Letter &l, const Number &n)
{
    validatePosition(l, n);
    auto it = cardPositions.find({l, n});
    if (it == cardPositions.end())
        return false;

    if (!it->second.second)
        return false;
    it->second.second = false;
    it->second.first->isFaceUp = false;
    return true;
}

/**
 * @brief Retrieves the card at the given position.
 * @param l The row identifier (Letter A–E).
 * @param n The column identifier (Number 1–5).
 * @return Pointer to the Card at the position, or nullptr if no card exists.
 * @throw OutOfRange if the position is invalid.
 */
Card *Board::getCard(const Letter &l, const Number &n)
{
    validatePosition(l, n);
    auto it = cardPositions.find({l, n});
    return it != cardPositions.end() ? it->second.first : nullptr;
}

/**
 * @brief Sets a card at the given position, replacing any existing card.
 * @param l The row identifier (Letter A–E).
 * @param n The column identifier (Number 1–5).
 * @param card Pointer to the Card to be placed.
 * @throw OutOfRange if the position is invalid.
 */
void Board::setCard(const Letter &l, const Number &n, Card *card)
{
    validatePosition(l, n);
    auto it = cardPositions.find({l, n});
    if (it != cardPositions.end())
    {
        delete it->second.first;
    }
    bool isUp = it != cardPositions.end() ? it->second.second : false;
    card->isFaceUp = isUp;
    cardPositions[{l, n}] = {card, isUp};
}

/**
 * @brief Turns all cards on the board face down.
 */
void Board::allFacesDown()
{
    for (auto &pair : cardPositions)
    {
        pair.second.second = false;
        pair.second.first->isFaceUp = false;
    }
}

/**
 * @brief Prints the board in Expert Display Mode.
 *
 * Displays only face-up cards in three rows of card content followed by one row of positions.
 * Positions are shown in "Letter+Number" format (A–E + 1–5), excluding the center C3.
 *
 * @param os The output stream to write to.
 */
void Board::printExpertDisplay(std::ostream& os) const {
    std::vector<Card*> faceUpCards;
    std::vector<std::string> cardPositionsList;

    for (auto& posCardPair : cardPositions) {
        Letter cardRow = posCardPair.first.first;
        Number cardCol = posCardPair.first.second;
        Card* currentCard = posCardPair.second.first;
        bool isCardFaceUp = posCardPair.second.second;

        if (isCardFaceUp) {
            std::string rowStr(1, 'A' + static_cast<int>(cardRow));
            std::string colStr = std::to_string(static_cast<int>(cardCol) + 1);
            faceUpCards.push_back(currentCard);
            cardPositionsList.push_back(rowStr + colStr);
        }
    }

    if (faceUpCards.empty()) {
        os << "No face-up cards (Expert Display Mode)\n";
        return;
    }

    for (size_t i = 0; i < faceUpCards.size(); ++i) {
        os << (*faceUpCards[i])(0);
        if (i != faceUpCards.size() - 1) os << " ";
    }
    os << "\n";

    for (size_t i = 0; i < faceUpCards.size(); ++i) {
        os << (*faceUpCards[i])(1);
        if (i != faceUpCards.size() - 1) os << " ";
    }
    os << "\n";

    for (size_t i = 0; i < faceUpCards.size(); ++i) {
        os << (*faceUpCards[i])(2);
        if (i != faceUpCards.size() - 1) os << " ";
    }
    os << "\n";

    for (size_t i = 0; i < cardPositionsList.size(); ++i) {
        os << cardPositionsList[i];
        if (i != cardPositionsList.size() - 1) os << " ";
    }
    os << "\n";
}

/**
 * @brief Prints the board in Basic Display Mode.
 *
 * Displays the full 19×19 grid representation of the board,
 * including row and column labels, with the center C3 left empty.
 *
 * @param os The output stream to write to.
 */
void Board::printBasicDisplay(std::ostream &os) const
{
    const std::string rowLabels = "ABCDE";

    for (int boardRow = 0; boardRow < 19; ++boardRow)
    {
        int cardRowGroup = boardRow / 4;
        if (cardRowGroup >= 5)
            break;

        if (boardRow % 4 == 0)
        {
            os << rowLabels[cardRowGroup] << " ";
        }
        else
        {
            os << "  ";
        }

        for (int boardCol = 0; boardCol < 19; ++boardCol)
        {
            int cardColGroup = boardCol / 4;
            if (cardColGroup >= 5)
                break;

            if (boardRow % 4 == 3 || boardCol % 4 == 3)
            {
                os << " ";
                continue;
            }

            Letter l = static_cast<Letter>(cardRowGroup);
            Number n = static_cast<Number>(cardColGroup);

            if (isCenterPosition(l, n))
            {
                os << " ";
                continue;
            }

            auto it = cardPositions.find({l, n});
            if (it == cardPositions.end())
            {
                os << " ";
                continue;
            }

            int cardInnerRow = boardRow % 4;
            int cardInnerCol = boardCol % 4;

            Card *card = it->second.first;
            std::string cardRowStr = (*card)(cardInnerRow);
            os << cardRowStr[cardInnerCol];
        }
        os << "\n";
    }

    os << "  ";
    for (int n = 0; n < 5; ++n)
    {
        os << " " << (n + 1) << " ";
        if (n < 4)
            os << " ";
    }
    os << "\n";
}

/**
 * @brief Overloaded stream operator for printing the board.
 *
 * Prints the board in either Expert Display Mode or Basic Display Mode,
 * depending on the current configuration.
 *
 * @param os Output stream.
 * @param board The Board object to print.
 * @return Reference to the output stream.
 */
std::ostream &operator<<(std::ostream &os, const Board &board)
{
    if (board.expertDisplay)
    {
        board.printExpertDisplay(os);
    }
    else
    {
        board.printBasicDisplay(os);
    }
    return os;
}
