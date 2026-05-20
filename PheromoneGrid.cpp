#include "PheromoneGrid.h"
#include <cmath>
#include <algorithm>

PheromoneGrid::PheromoneGrid(float width, float height, float cellSize)
    : m_cellSize(cellSize) {
    m_width = static_cast<int>(std::ceil(width / cellSize));
    m_height = static_cast<int>(std::ceil(height / cellSize));
    m_grid.resize(m_width * m_height);
}

void PheromoneGrid::update(float dt) {
    // Evaporation
    float decay = std::pow(0.5f, dt / 10.0f); // Half-life of 10 seconds
    for (auto& cell : m_grid) {
        for (int i = 0; i < 3; ++i) {
            cell.toFood[i] *= decay;
            if (cell.toFood[i] < 0.01f) cell.toFood[i] = 0.0f;
            
            cell.toHome[i] *= decay;
            if (cell.toHome[i] < 0.01f) cell.toHome[i] = 0.0f;
        }
    }
}

void PheromoneGrid::addPheromone(sf::Vector2f pos, ColonyID col, bool isToFood, float amount) {
    int x = static_cast<int>(pos.x / m_cellSize);
    int y = static_cast<int>(pos.y / m_cellSize);
    
    if (x >= 0 && x < m_width && y >= 0 && y < m_height) {
        int idx = getIndex(x, y);
        int cIdx = colToInt(col);
        if (isToFood) {
            m_grid[idx].toFood[cIdx] = std::min(m_grid[idx].toFood[cIdx] + amount, 1000.0f);
        } else {
            m_grid[idx].toHome[cIdx] = std::min(m_grid[idx].toHome[cIdx] + amount, 1000.0f);
        }
    }
}

float PheromoneGrid::getPheromone(sf::Vector2f pos, ColonyID col, bool isToFood) const {
    int x = static_cast<int>(pos.x / m_cellSize);
    int y = static_cast<int>(pos.y / m_cellSize);
    
    if (x >= 0 && x < m_width && y >= 0 && y < m_height) {
        int cIdx = colToInt(col);
        return isToFood ? m_grid[getIndex(x, y)].toFood[cIdx] : m_grid[getIndex(x, y)].toHome[cIdx];
    }
    return 0.0f;
}

void PheromoneGrid::clearPheromones() {
    for (auto& cell : m_grid) {
        for (int i = 0; i < 3; ++i) {
            cell.toFood[i] = 0.0f;
            cell.toHome[i] = 0.0f;
        }
    }
}

float PheromoneGrid::sampleArea(sf::Vector2f pos, ColonyID col, bool isToFood, float radius) const {
    int cx = static_cast<int>(pos.x / m_cellSize);
    int cy = static_cast<int>(pos.y / m_cellSize);
    int r = static_cast<int>(radius / m_cellSize) + 1;
    
    float total = 0.0f;
    int cIdx = colToInt(col);
    
    for (int y = cy - r; y <= cy + r; ++y) {
        for (int x = cx - r; x <= cx + r; ++x) {
            if (x >= 0 && x < m_width && y >= 0 && y < m_height) {
                float dx = (x * m_cellSize + m_cellSize * 0.5f) - pos.x;
                float dy = (y * m_cellSize + m_cellSize * 0.5f) - pos.y;
                if (dx*dx + dy*dy <= radius*radius) {
                    total += isToFood ? m_grid[getIndex(x, y)].toFood[cIdx] : m_grid[getIndex(x, y)].toHome[cIdx];
                }
            }
        }
    }
    return total;
}
