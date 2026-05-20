#pragma once
#include "BaseObject.h"

/**
 * @brief Zasob na mapie – jedzenie (liscie) lub woda.
 *
 * Mrowki-nosicze zbieraja zasoby i przenoszą je do mrowiska.
 * Zasob jest usuwany z mapy gdy jego ilosc osiagnie zero.
 */
class Resource : public BaseObject {
private:
    ResourceType m_type;   ///< Typ zasobu (Leaf lub Water).
    float        m_amount; ///< Aktualna ilosc zasobu.

public:
    /// @brief Konstruktor – ustawia typ, pozycje i ilosc zasobu.
    Resource(ResourceType type, sf::Vector2f pos, float amount);

    void draw(sf::RenderWindow& window) override;
    void update(float dt) override;
    sf::FloatRect getBounds() const override;
    std::string getStatsString() const override;

    ResourceType getType()   const { return m_type; }   ///< Zwraca typ zasobu.
    float        getAmount() const { return m_amount; } ///< Zwraca aktualna ilosc.

    /// @brief Pobiera podana ilosc zasobu (zmniejsza m_amount).
    void consume(float amount) { m_amount -= amount; if (m_amount < 0) m_amount = 0; }

    /// @brief Zwraca true gdy zasob jest wyczerpany.
    bool isEmpty() const { return m_amount <= 0; }
};