#ifndef DECKFACTORY_H
#define DECKFACTORY_H

#include <vector>
#include <algorithm> // for random_shuffle

/**
 * @class DeckFactory
 * @brief A generic factory class for managing a deck of dynamically allocated objects.
 *
 * This template class provides basic deck operations such as shuffling,
 * retrieving the next element, and checking if the deck is empty.
 * It ensures proper memory cleanup of all allocated objects in its destructor.
 *
 * @tparam T The type of objects stored in the deck.
 */
template <typename T>
class DeckFactory {
public:
    /**
     * @brief Virtual destructor to ensure derived class destructors are called.
     *
     * Frees all dynamically allocated objects stored in the deck.
     */
    virtual ~DeckFactory() {
        for (T* item : deck) delete item;
        deck.clear();
    }

    /**
     * @brief Shuffles the deck and resets the current index.
     *
     * Uses std::random_shuffle to randomize the order of elements.
     */
    virtual void shuffle() {
        std::random_shuffle(deck.begin(), deck.end());
        currentIndex = 0;
    }

    /**
     * @brief Retrieves the next element from the deck.
     * @return Pointer to the next element, or nullptr if no elements remain.
     */
    virtual T* getNext() {
        if (isEmpty()) return nullptr;
        return deck[currentIndex++];
    }

    /**
     * @brief Checks whether the deck is empty.
     * @return True if all elements have been drawn, false otherwise.
     */
    virtual bool isEmpty() const {
        return currentIndex >= deck.size();
    }

protected:
    std::vector<T*> deck;   ///< Container storing pointers to deck elements.
    int currentIndex = 0;   ///< Index of the next element to be retrieved.
};

#endif // DECKFACTORY_H
