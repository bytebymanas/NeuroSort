#include "Visualizer.h"
#include <algorithm>
#include <cmath>

// ── public ──────────────────────────────────────────────────────────

void Visualizer::setData(const std::vector<int>& data) {
    m_data = data;
}

std::vector<int>& Visualizer::getData() {
    return m_data;
}

void Visualizer::setCompare(int a, int b) {
    m_compareA = a;
    m_compareB = b;
    m_swapA = -1;
    m_swapB = -1;
}

void Visualizer::setSwap(int a, int b) {
    m_swapA = a;
    m_swapB = b;
    m_compareA = -1;
    m_compareB = -1;
}

void Visualizer::markSorted(int index) {
    m_sorted.insert(index);
}

void Visualizer::markSortedRange(int lo, int hi) {
    for (int i = lo; i <= hi; ++i)
        m_sorted.insert(i);
}

void Visualizer::clearHighlights() {
    m_compareA = m_compareB = -1;
    m_swapA = m_swapB = -1;
    m_sorted.clear();
}

void Visualizer::clearActiveHighlights() {
    m_compareA = m_compareB = -1;
    m_swapA = m_swapB = -1;
}

// ── draw ────────────────────────────────────────────────────────────

void Visualizer::draw(sf::RenderTarget& target) const {
    if (m_data.empty()) return;

    const sf::Vector2u winSize = target.getSize();
    const float areaW = static_cast<float>(winSize.x) - PADDING_LEFT - PADDING_RIGHT;
    const float areaH = static_cast<float>(winSize.y) - PADDING_TOP  - PADDING_BOTTOM;

    const int   n       = static_cast<int>(m_data.size());
    const float totalGap = BAR_GAP * static_cast<float>(n - 1);
    const float barW    = (areaW - totalGap) / static_cast<float>(n);

    // Find min / max for scaling
    auto mmPair = std::minmax_element(m_data.begin(), m_data.end());
    const float minVal = static_cast<float>(*mmPair.first);
    const float maxVal = static_cast<float>(*mmPair.second);
    const float range  = (maxVal - minVal > 0.f) ? (maxVal - minVal) : 1.f;

    for (int i = 0; i < n; ++i) {
        // Normalise value to [0, 1]
        const float t = (static_cast<float>(m_data[i]) - minVal) / range;

        // Bar height proportional to area (minimum 3px for visibility)
        const float barH = std::max(3.f, t * areaH);

        // Position: bars sit on the bottom padding line
        const float x = PADDING_LEFT + static_cast<float>(i) * (barW + BAR_GAP);
        const float y = static_cast<float>(winSize.y) - PADDING_BOTTOM - barH;

        sf::RectangleShape bar(sf::Vector2f(barW, barH));
        bar.setPosition(x, y);

        // Determine color by priority: swap > compare > sorted > default
        if (i == m_swapA || i == m_swapB) {
            bar.setFillColor(swapColor());
        } else if (i == m_compareA || i == m_compareB) {
            bar.setFillColor(compareColor());
        } else if (m_sorted.count(i)) {
            bar.setFillColor(sortedColor());
        } else {
            bar.setFillColor(barColor(t));
        }

        target.draw(bar);
    }
}

// ── private colour helpers ──────────────────────────────────────────

sf::Color Visualizer::barColor(float t) {
    // Smooth indigo → teal → cyan gradient
    const float r = 60.f  + t * 30.f;
    const float g = 80.f  + t * 100.f;
    const float b = 180.f + t * 40.f;
    return sf::Color(
        static_cast<sf::Uint8>(r),
        static_cast<sf::Uint8>(g),
        static_cast<sf::Uint8>(b)
    );
}

sf::Color Visualizer::compareColor() {
    return sf::Color(60, 180, 255);     // sky blue
}

sf::Color Visualizer::swapColor() {
    return sf::Color(255, 90, 70);      // coral red
}

sf::Color Visualizer::sortedColor() {
    return sf::Color(80, 220, 110);     // fresh green
}
