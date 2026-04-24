#pragma once
#include "Visualizer.h"
#include <SFML/Graphics.hpp>
#include <vector>
#include <algorithm>
#include <functional>

// Forward declaration
class HUD;

//  AnimatedSorter
//  Re-implements Quick / Merge / Heap sort with rendering hooks.
//  SortingEngine is NOT modified — this is a parallel visual-only layer.

class AnimatedSorter {
public:
    AnimatedSorter(sf::RenderWindow& window, Visualizer& viz)
        : m_window(window), m_viz(viz) {}

    // Delay in milliseconds between visual steps
    void setDelay(int ms) { m_delayMs = ms; }
    int  getDelay() const { return m_delayMs; }

    // Optional HUD overlay drawn every frame during animation
    void setHUD(HUD* hud) { m_hud = hud; }

    // Run animated sorts (operate on viz's internal data)
    void quickSort();
    void mergeSort();
    void heapSort();

    // Was the window closed mid-sort?
    bool wasCancelled() const { return m_cancelled; }

private:
    sf::RenderWindow& m_window;
    Visualizer&       m_viz;
    HUD*  m_hud      = nullptr;
    int   m_delayMs  = 30;
    bool  m_cancelled = false;

    // Render one frame + process events + delay
    void renderFrame();

    // Quick sort internals
    void qsImpl(std::vector<int>& arr, int lo, int hi);
    int  qsPartition(std::vector<int>& arr, int lo, int hi);

    // Merge sort internals
    void msImpl(std::vector<int>& arr, int lo, int hi);
    void msMerge(std::vector<int>& arr, int lo, int mid, int hi);

    // Heap sort internals
    void hsHeapify(std::vector<int>& arr, int n, int i);
};
