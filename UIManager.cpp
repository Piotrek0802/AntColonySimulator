#include "UIManager.h"
#include <iostream>
#include <string>
#include <cstdint>

// ---- Paleta kolorow ----
static const sf::Color C_PANEL_BG    = sf::Color(22, 22, 35, 245);
static const sf::Color C_PANEL_BOR   = sf::Color(70, 70, 110, 200);
static const sf::Color C_TEXT_MAIN   = sf::Color(220, 220, 255);
static const sf::Color C_TEXT_DIM    = sf::Color(140, 140, 180);
static const sf::Color C_TEXT_SHADOW = sf::Color(0, 0, 0, 180);

// ---- Kolory przyciskow ----
static const sf::Color C_BTN_START1  = sf::Color(20, 140, 60);
static const sf::Color C_BTN_START2  = sf::Color(50, 180, 90);
static const sf::Color C_BTN_STOP1   = sf::Color(160, 30, 30);
static const sf::Color C_BTN_STOP2   = sf::Color(200, 60, 60);
static const sf::Color C_BTN_RESET1  = sf::Color(150, 110, 0);
static const sf::Color C_BTN_RESET2  = sf::Color(200, 155, 30);
static const sf::Color C_BTN_RESULT1 = sf::Color(40, 60, 180);
static const sf::Color C_BTN_RESULT2 = sf::Color(80, 110, 220);
static const sf::Color C_BTN_SET1    = sf::Color(80, 60, 140);
static const sf::Color C_BTN_SET2    = sf::Color(110, 85, 175);
static const sf::Color C_BTN_SPEED1  = sf::Color(45, 45, 75);
static const sf::Color C_BTN_SPEED2  = sf::Color(70, 70, 110);

UIManager::UIManager() {
    if (!m_font.openFromFile("arial.ttf"))
        std::cerr << "BLAD: Brak pliku arial.ttf\n";

    // Viewporty
    m_mapView.setViewport(sf::FloatRect({0.0f, 0.0f}, {0.75f, 0.70f}));
    m_statsView.setViewport(sf::FloatRect({0.75f, 0.0f}, {0.25f, 0.70f}));
    m_graphView.setViewport(sf::FloatRect({0.0f, 0.70f}, {0.75f, 0.30f}));
    m_controlsView.setViewport(sf::FloatRect({0.75f, 0.70f}, {0.25f, 0.30f}));

    m_mapView.setSize({4000.0f, 4000.0f});
    m_mapView.setCenter({2000.0f, 2000.0f});
    m_statsView.setSize({400.0f, 700.0f});
    m_statsView.setCenter({200.0f, 350.0f});
    m_graphView.setSize({1200.0f, 300.0f});
    m_graphView.setCenter({600.0f, 150.0f});
    m_controlsView.setSize({400.0f, 300.0f});
    m_controlsView.setCenter({200.0f, 150.0f});

    // Przyciski sterowania
    m_controlsButtons.push_back({ {{15.f,  15.f}, {110.f, 44.f}}, "START",  UIAction::Start,          C_BTN_START1,  C_BTN_START2  });
    m_controlsButtons.push_back({ {{137.f, 15.f}, {110.f, 44.f}}, "STOP",   UIAction::Stop,           C_BTN_STOP1,   C_BTN_STOP2   });
    m_controlsButtons.push_back({ {{259.f, 15.f}, {126.f, 44.f}}, "RESET",  UIAction::Reset,          C_BTN_RESET1,  C_BTN_RESET2  });
    m_controlsButtons.push_back({ {{170.f, 90.f}, {100.f, 36.f}}, "USTAW",  UIAction::SetCustomSpeed, C_BTN_SET1,    C_BTN_SET2    });
    m_controlsButtons.push_back({ {{15.f, 145.f}, {370.f, 44.f}}, "WYNIKI", UIAction::Results,        C_BTN_RESULT1, C_BTN_RESULT2 });
    m_controlsButtons.push_back({ {{15.f, 200.f}, {115.f, 36.f}}, "x1",     UIAction::Speed1x,        C_BTN_SPEED1,  C_BTN_SPEED2  });
    m_controlsButtons.push_back({ {{140.f,200.f}, {115.f, 36.f}}, "x2",     UIAction::Speed2x,        C_BTN_SPEED1,  C_BTN_SPEED2  });
    m_controlsButtons.push_back({ {{265.f,200.f}, {120.f, 36.f}}, "x10",    UIAction::Speed10x,       C_BTN_SPEED1,  C_BTN_SPEED2  });

    // Przyciski wykresu (kolonie + all)
    m_graphButtons.push_back({ {{15.f,  15.f}, {110.f, 28.f}}, "Czerwone",   UIAction::None, sf::Color(180,30,30),  sf::Color(220,60,60)  });
    m_graphButtons.push_back({ {{135.f, 15.f}, {110.f, 28.f}}, "Niebieskie", UIAction::None, sf::Color(30,60,180),  sf::Color(60,100,220) });
    m_graphButtons.push_back({ {{255.f, 15.f}, {110.f, 28.f}}, "Zielone",    UIAction::None, sf::Color(30,140,40),  sf::Color(60,190,80)  });
    m_graphButtons.push_back({ {{375.f, 15.f}, {110.f, 28.f}}, "Wszystkie",  UIAction::None, sf::Color(80,60,120),  sf::Color(110,90,160) });
}

void UIManager::handleResize(unsigned int, unsigned int) {
    // Viewporty sa procentowe – skaluja sie automatycznie
}

UIAction UIManager::handleMouseClick(sf::Vector2i mousePos, sf::RenderWindow& window) {
    sf::Vector2f controlsPos = window.mapPixelToCoords(mousePos, m_controlsView);

    m_isTypingSpeed = m_speedInputRect.contains(controlsPos);

    for (size_t i = 0; i < m_controlsButtons.size(); ++i) {
        if (m_controlsButtons[i].rect.contains(controlsPos))
            return m_controlsButtons[i].action;
    }

    sf::Vector2f graphPos = window.mapPixelToCoords(mousePos, m_graphView);
    for (size_t i = 0; i < m_graphButtons.size(); ++i) {
        if (m_graphButtons[i].rect.contains(graphPos)) {
            m_selectedGraphIdx = (int)i;
            return UIAction::None;
        }
    }

    return UIAction::None;
}

void UIManager::handleTextEntered(std::uint32_t unicode) {
    if (!m_isTypingSpeed) return;
    if (unicode == 8 && !m_speedInputText.empty()) {
        m_speedInputText.pop_back();
    } else if (unicode >= '0' && unicode <= '9') {
        m_speedInputText += static_cast<char>(unicode);
    } else if (unicode == '.') {
        if (m_speedInputText.find('.') == std::string::npos)
            m_speedInputText += '.';
    }
}

void UIManager::updateGraphs(const std::vector<Anthill*>& anthills) {
    if (m_graphTimer.getElapsedTime().asSeconds() > 1.0f) {
        int r = 0, b = 0, g = 0;
        for (size_t i = 0; i < anthills.size(); ++i) {
            if      (anthills[i]->getColony() == ColonyID::Red)   r += anthills[i]->getPopulation();
            else if (anthills[i]->getColony() == ColonyID::Blue)  b += anthills[i]->getPopulation();
            else if (anthills[i]->getColony() == ColonyID::Green) g += anthills[i]->getPopulation();
        }
        m_popHistoryRed.push_back(r);
        m_popHistoryBlue.push_back(b);
        m_popHistoryGreen.push_back(g);

        const int maxHistory = 120;
        if ((int)m_popHistoryRed.size()   > maxHistory) m_popHistoryRed.erase(m_popHistoryRed.begin());
        if ((int)m_popHistoryBlue.size()  > maxHistory) m_popHistoryBlue.erase(m_popHistoryBlue.begin());
        if ((int)m_popHistoryGreen.size() > maxHistory) m_popHistoryGreen.erase(m_popHistoryGreen.begin());
        m_graphTimer.restart();
    }
}

// ---- Pomocnicze metody rysowania ----

void UIManager::drawPanel(sf::RenderWindow& window, sf::Vector2f pos, sf::Vector2f size,
                          sf::Color fill, sf::Color border) const {
    sf::RectangleShape bg(size);
    bg.setPosition(pos);
    bg.setFillColor(fill);
    bg.setOutlineColor(border);
    bg.setOutlineThickness(1.5f);
    window.draw(bg);
}

void UIManager::drawButton(sf::RenderWindow& window, const Button& btn) const {
    // Tlo przycisku – bez zadnych dodatkowych warstw ktore powodowaly artefakty
    sf::RectangleShape shape(btn.rect.size);
    shape.setPosition(btn.rect.position);
    shape.setFillColor(btn.colorFrom);
    shape.setOutlineColor(btn.colorTo);
    shape.setOutlineThickness(1.0f);
    window.draw(shape);

    // Tekst wycentrowany przez getLocalBounds (nie heurystyka mnozenia)
    sf::Text t(m_font, btn.label, 16);
    sf::FloatRect tb = t.getLocalBounds();
    t.setOrigin({tb.position.x + tb.size.x / 2.0f,
                 tb.position.y + tb.size.y / 2.0f});
    t.setPosition(btn.rect.position + btn.rect.size / 2.0f);
    t.setFillColor(C_TEXT_MAIN);
    window.draw(t);
}

void UIManager::drawShadowText(sf::RenderWindow& window, const std::string& str,
                               unsigned int charSize, sf::Vector2f pos, sf::Color color) const {
    sf::Text shadow(m_font, str, charSize);
    shadow.setPosition(pos + sf::Vector2f(1.f, 1.f));
    shadow.setFillColor(C_TEXT_SHADOW);
    window.draw(shadow);

    sf::Text text(m_font, str, charSize);
    text.setPosition(pos);
    text.setFillColor(color);
    window.draw(text);
}

void UIManager::drawStatsPanel(sf::RenderWindow& window, const std::vector<Anthill*>& anthills) const {
    drawPanel(window, {0.f, 0.f}, {400.f, 700.f}, C_PANEL_BG, C_PANEL_BOR);
    drawShadowText(window, "STATYSTYKI", 20, {15.f, 12.f}, sf::Color(180, 180, 255));

    sf::RectangleShape sep({370.f, 1.f});
    sep.setPosition({15.f, 38.f});
    sep.setFillColor(C_PANEL_BOR);
    window.draw(sep);

    if (m_selectedObj) {
        std::string stats = m_selectedObj->getStatsString();
        float y = 52.0f;
        std::string line;
        for (char c : stats) {
            if (c == '\n') {
                if (!line.empty()) {
                    sf::Color col = (line.find(':') == std::string::npos)
                        ? sf::Color(200, 200, 255) : C_TEXT_MAIN;
                    drawShadowText(window, line, 18, {18.f, y}, col);
                }
                y += 26.0f;
                line.clear();
            } else {
                line += c;
            }
        }
        if (!line.empty()) drawShadowText(window, line, 18, {18.f, y}, C_TEXT_MAIN);
    } else {
        drawShadowText(window, "Kliknij obiekt na mapie", 16, {18.f, 55.f}, C_TEXT_DIM);

        float y = 110.0f;
        drawShadowText(window, "--- Aktualny stan ---", 16, {18.f, y}, sf::Color(150, 150, 200));
        y += 30.0f;

        struct ColInfo { ColonyID id; const char* name; sf::Color color; };
        ColInfo cols[3] = {
            { ColonyID::Red,   "Czerwona",  sf::Color(220, 60, 60)  },
            { ColonyID::Blue,  "Niebieska", sf::Color(80, 130, 230) },
            { ColonyID::Green, "Zielona",   sf::Color(60, 190, 80)  }
        };

        for (int ci = 0; ci < 3; ++ci) {
            drawShadowText(window, std::string(cols[ci].name) + ":", 17, {18.f, y}, cols[ci].color);
            for (size_t h = 0; h < anthills.size(); ++h) {
                if (anthills[h]->getColony() == cols[ci].id) {
                    std::string info =
                        "  Pop: " + std::to_string(anthills[h]->getPopulation()) +
                        "  Grzybnia: " + std::to_string((int)anthills[h]->getFungusHealth()) + "%";
                    drawShadowText(window, info, 15, {18.f, y + 20.f}, C_TEXT_MAIN);
                    break;
                }
            }
            y += 50.0f;
        }
    }
}

void UIManager::drawResultsPanel(sf::RenderWindow& window, const std::vector<Anthill*>& anthills) const {
    drawPanel(window, {0.f, 0.f}, {400.f, 700.f}, sf::Color(10, 10, 30, 250), sf::Color(100, 100, 200));
    drawShadowText(window, "WYNIKI SYMULACJI", 20, {15.f, 12.f}, sf::Color(200, 200, 255));

    sf::RectangleShape sep({370.f, 1.f});
    sep.setPosition({15.f, 38.f});
    sep.setFillColor(sf::Color(100, 100, 200));
    window.draw(sep);

    struct ColInfo { ColonyID id; const char* name; sf::Color color; };
    ColInfo cols[3] = {
        { ColonyID::Red,   "Czerwona",  sf::Color(230, 70, 70)  },
        { ColonyID::Blue,  "Niebieska", sf::Color(80, 130, 240) },
        { ColonyID::Green, "Zielona",   sf::Color(60, 200, 80)  }
    };

    float y = 55.0f;
    for (int ci = 0; ci < 3; ++ci) {
        sf::RectangleShape bar({370.f, 2.f});
        bar.setPosition({15.f, y - 4.f});
        bar.setFillColor(cols[ci].color);
        window.draw(bar);

        drawShadowText(window, std::string("KOLONIA ") + cols[ci].name, 18, {18.f, y}, cols[ci].color);
        y += 26.0f;

        for (size_t h = 0; h < anthills.size(); ++h) {
            if (anthills[h]->getColony() == cols[ci].id) {
                drawShadowText(window, "Populacja:  " + std::to_string(anthills[h]->getPopulation()),  16, {25.f, y},        C_TEXT_MAIN); y += 22.f;
                drawShadowText(window, "Grzybnia:   " + std::to_string((int)anthills[h]->getFungusHealth()) + "%", 16, {25.f, y}, C_TEXT_MAIN); y += 22.f;
                drawShadowText(window, "Jedzenie:   " + std::to_string((int)anthills[h]->getFungusFood()),  16, {25.f, y},   C_TEXT_MAIN); y += 22.f;
                drawShadowText(window, "Woda:       " + std::to_string((int)anthills[h]->getFungusWater()), 16, {25.f, y},   C_TEXT_MAIN); y += 22.f;

                // Pasek populacji
                float maxPop  = 300.0f;
                float popFrac = (float)anthills[h]->getPopulation() / maxPop;
                if (popFrac > 1.0f) popFrac = 1.0f;
                sf::RectangleShape popBg({360.f, 10.f});
                popBg.setPosition({20.f, y});
                popBg.setFillColor(sf::Color(40, 40, 60));
                window.draw(popBg);
                sf::RectangleShape popFg({360.f * popFrac, 10.f});
                popFg.setPosition({20.f, y});
                popFg.setFillColor(cols[ci].color);
                window.draw(popFg);
                y += 20.f;
                break;
            }
        }
        y += 12.f;
    }
    drawShadowText(window, "[Kliknij WYNIKI by zamknac]", 14, {18.f, 650.f}, C_TEXT_DIM);
}

void UIManager::drawGraphPanel(sf::RenderWindow& window) const {
    drawPanel(window, {0.f, 0.f}, {1200.f, 300.f}, sf::Color(18, 18, 28, 240), C_PANEL_BOR);
    drawShadowText(window, "POPULACJA KOLONII", 16, {15.f, 10.f}, sf::Color(180, 180, 255));

    // Linie siatki poziome
    for (int i = 1; i <= 4; ++i) {
        sf::RectangleShape grid({1160.f, 1.f});
        grid.setPosition({20.f, 260.0f - i * 50.0f});
        grid.setFillColor(sf::Color(50, 50, 70, 150));
        window.draw(grid);
    }

    // Przyciski wyboru serii
    for (size_t i = 0; i < m_graphButtons.size(); ++i) {
        bool active = (m_selectedGraphIdx == (int)i);
        const Button& btn = m_graphButtons[i];

        sf::RectangleShape bg(btn.rect.size);
        bg.setPosition(btn.rect.position);
        bg.setFillColor(active ? btn.colorFrom : sf::Color(40, 40, 55));
        bg.setOutlineColor(btn.colorFrom);
        bg.setOutlineThickness(1.0f);
        window.draw(bg);

        drawShadowText(window, btn.label, 13,
            btn.rect.position + sf::Vector2f(6.f, 5.f),
            active ? sf::Color::White : sf::Color(180, 180, 220));
    }

    // Rysowanie linii wykresu
    const float graphLeft   = 20.0f;
    const float graphBottom = 260.0f;
    const float graphWidth  = 1160.0f;
    const float graphHeight = 200.0f;

    struct SeriesInfo {
        const std::vector<int>* data;
        sf::Color color;
        bool draw;
    };
    SeriesInfo series[3] = {
        { &m_popHistoryRed,   sf::Color(220, 60, 60),  (m_selectedGraphIdx == 0 || m_selectedGraphIdx == 3) },
        { &m_popHistoryBlue,  sf::Color(80, 130, 230), (m_selectedGraphIdx == 1 || m_selectedGraphIdx == 3) },
        { &m_popHistoryGreen, sf::Color(60, 190, 80),  (m_selectedGraphIdx == 2 || m_selectedGraphIdx == 3) },
    };

    // Znajdz max dla skalowania osi Y
    int maxVal = 50;
    for (int s = 0; s < 3; ++s)
        for (size_t k = 0; k < series[s].data->size(); ++k)
            if ((*series[s].data)[k] > maxVal) maxVal = (*series[s].data)[k];

    for (int s = 0; s < 3; ++s) {
        if (!series[s].draw || series[s].data->size() < 2) continue;
        const std::vector<int>& hist = *series[s].data;

        sf::VertexArray lines(sf::PrimitiveType::LineStrip);
        float xStep = graphWidth / (float)(hist.size() - 1);
        for (size_t k = 0; k < hist.size(); ++k) {
            float xPos = graphLeft + k * xStep;
            float yPos = graphBottom - (hist[k] / (float)maxVal) * graphHeight;
            if (yPos < 50.0f) yPos = 50.0f;
            lines.append(sf::Vertex({xPos, yPos}, series[s].color));
        }
        window.draw(lines);

        // Wartosc ostatnia
        if (!hist.empty()) {
            float lastX = graphLeft + (hist.size() - 1) * xStep;
            float lastY = graphBottom - (hist.back() / (float)maxVal) * graphHeight;
            if (lastY < 50.0f) lastY = 50.0f;
            drawShadowText(window, std::to_string(hist.back()), 12,
                {lastX - 10.f, lastY - 18.f}, series[s].color);
        }
    }
}

void UIManager::drawControlsPanel(sf::RenderWindow& window) const {
    drawPanel(window, {0.f, 0.f}, {400.f, 300.f}, C_PANEL_BG, C_PANEL_BOR);
    drawShadowText(window, "STEROWANIE", 18, {15.f, 10.f}, sf::Color(180, 180, 255));

    sf::RectangleShape sep({370.f, 1.f});
    sep.setPosition({15.f, 32.f});
    sep.setFillColor(C_PANEL_BOR);
    window.draw(sep);

    drawShadowText(window, "Predkosc symulacji:", 14, {15.f, 68.f}, C_TEXT_DIM);

    // Pole inputa predkosci
    sf::Color inputColor = m_isTypingSpeed ? sf::Color(60, 60, 100) : sf::Color(35, 35, 55);
    sf::RectangleShape inputBg(m_speedInputRect.size);
    inputBg.setPosition(m_speedInputRect.position);
    inputBg.setFillColor(inputColor);
    inputBg.setOutlineColor(m_isTypingSpeed ? sf::Color(150, 150, 255) : C_PANEL_BOR);
    inputBg.setOutlineThickness(1.5f);
    window.draw(inputBg);

    drawShadowText(window, m_speedInputText + (m_isTypingSpeed ? "_" : ""), 16,
        {m_speedInputRect.position.x + 8.f, m_speedInputRect.position.y + 8.f}, C_TEXT_MAIN);

    // Wszystkie przyciski
    for (size_t i = 0; i < m_controlsButtons.size(); ++i)
        drawButton(window, m_controlsButtons[i]);
}

void UIManager::draw(sf::RenderWindow& window,
                     const std::vector<BaseObject*>& /*objects*/,
                     const std::vector<Anthill*>& anthills) {
    window.setView(m_statsView);
    if (m_showResults)
        drawResultsPanel(window, anthills);
    else
        drawStatsPanel(window, anthills);

    window.setView(m_graphView);
    drawGraphPanel(window);

    window.setView(m_controlsView);
    drawControlsPanel(window);

    window.setView(window.getDefaultView());
}