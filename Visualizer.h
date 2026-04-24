#pragma once
#include <SFML/Graphics.hpp>
#include <vector>
#include <set>

enum class HighlightType { NONE, COMPARE, SWAP, SORTED };

class Visualizer {
public:
    // Padding around the bar area (pixels)
    static constexpr float PADDING_TOP    = 40.f;
    static constexpr float PADDING_BOTTOM = 40.f;
    static constexpr float PADDING_LEFT   = 40.f;
    static constexpr float PADDING_RIGHT  = 40.f;
    static constexpr float BAR_GAP        = 1.f;

    // Set the dataset to render (copies the data)
    void setData(const std::vector<int>& data);

    // Direct access to the internal data (for in-place animated sorting)
    std::vector<int>& getData();

    // Draw bars into the given render target
    void draw(sf::RenderTarget& target) const;

    // Highlight two indices as being compared
    void setCompare(int a, int b);

    // Highlight two indices as being swapped
    void setSwap(int a, int b);

    // Mark an index as sorted (final position)
    void markSorted(int index);

    // Mark a range as sorted
    void markSortedRange(int lo, int hi);

    // Clear all highlights
    void clearHighlights();

    // Clear only compare/swap (keep sorted marks)
    void clearActiveHighlights();

private:
    std::vector<int> m_data;
    int m_compareA = -1;
    int m_compareB = -1;
    int m_swapA    = -1;
    int m_swapB    = -1;
    std::set<int> m_sorted;   // indices in final sorted position

    // Colour helpers
    static sf::Color barColor(float t);
    static sf::Color compareColor();     // cyan-blue
    static sf::Color swapColor();        // bright red-orange
    static sf::Color sortedColor();      // bright green
};
