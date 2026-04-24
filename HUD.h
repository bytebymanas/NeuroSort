#pragma once
#include <SFML/Graphics.hpp>
#include <string>
#include <vector>

// Per-algorithm result for comparison mode
struct CompResult {
    std::string name;
    double timeMs;
    long long comps;
    long long swaps;
    bool stable;
    bool fastest;
};

// On-screen HUD for Smart Sorting Studio
class HUD {
public:
    bool load(const std::string& fontPath);

    // State setters
    void setAlgorithm(const std::string& name);
    void setStatus(const std::string& status);
    void setSpeed(int delayMs);
    void setElementCount(int n);

    // Single-sort metrics
    void setMetrics(double timeMs, long long comps, long long swaps, bool stable);
    void clearMetrics();

    // Comparison mode
    void setComparisonResults(const std::vector<CompResult>& results);
    void clearComparison();

    void draw(sf::RenderTarget& target) const;

private:
    sf::Font m_font;
    std::string m_algorithm = "QUICK SORT";
    std::string m_status    = "READY";
    int m_speed    = 30;
    int m_elements = 0;

    // Single-sort metrics
    bool      m_hasMetrics = false;
    double    m_timeMs     = 0.0;
    long long m_comps      = 0;
    long long m_swaps      = 0;
    bool      m_stable     = false;

    // Comparison results
    bool m_hasComparison = false;
    std::vector<CompResult> m_compResults;

    sf::Text makeText(const std::string& str, unsigned size, sf::Color color,
                      float x, float y) const;

    void drawSingleMetrics(sf::RenderTarget& target, float W) const;
    void drawComparisonPanel(sf::RenderTarget& target, float W) const;
};
