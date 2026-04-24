#include "AnimatedSorter.h"
#include "HUD.h"
#include <SFML/System/Sleep.hpp>
#include <utility>

// ── render helper ───────────────────────────────────────────────────

void AnimatedSorter::renderFrame() {
    // Process window events so it stays responsive
    while (const auto event = m_window.pollEvent()) {
        if (event->is<sf::Event::Closed>()) {
            m_window.close();
            m_cancelled = true;
            return;
        }
    }

    m_window.clear(sf::Color(18, 18, 28));
    m_viz.draw(m_window);
    if (m_hud) m_hud->draw(m_window);
    m_window.display();

    sf::sleep(sf::milliseconds(m_delayMs));
}

// ═══════════════════════════════════════════════════════════════════
//  QUICK SORT (animated)
// ═══════════════════════════════════════════════════════════════════

void AnimatedSorter::quickSort() {
    m_cancelled = false;
    m_viz.clearHighlights();
    auto& arr = m_viz.getData();
    if (!arr.empty())
        qsImpl(arr, 0, static_cast<int>(arr.size()) - 1);

    // Flash all green when done
    if (!m_cancelled)
        m_viz.markSortedRange(0, static_cast<int>(arr.size()) - 1);
    renderFrame();
}

int AnimatedSorter::qsPartition(std::vector<int>& arr, int lo, int hi) {
    int pivot = arr[hi];
    int i = lo - 1;

    for (int j = lo; j < hi && !m_cancelled; ++j) {
        // Show comparison
        m_viz.setCompare(j, hi);
        renderFrame();
        if (m_cancelled) return i + 1;

        if (arr[j] <= pivot) {
            ++i;
            // Show swap
            m_viz.setSwap(i, j);
            std::swap(arr[i], arr[j]);
            renderFrame();
            if (m_cancelled) return i + 1;
        }
    }

    // Place pivot
    m_viz.setSwap(i + 1, hi);
    std::swap(arr[i + 1], arr[hi]);
    renderFrame();

    // Pivot is in final position
    m_viz.markSorted(i + 1);
    m_viz.clearActiveHighlights();

    return i + 1;
}

void AnimatedSorter::qsImpl(std::vector<int>& arr, int lo, int hi) {
    if (lo < hi && !m_cancelled) {
        int p = qsPartition(arr, lo, hi);
        qsImpl(arr, lo, p - 1);
        qsImpl(arr, p + 1, hi);
    }
    // Single element is sorted
    if (lo == hi)
        m_viz.markSorted(lo);
}

// ═══════════════════════════════════════════════════════════════════
//  MERGE SORT (animated)
// ═══════════════════════════════════════════════════════════════════

void AnimatedSorter::mergeSort() {
    m_cancelled = false;
    m_viz.clearHighlights();
    auto& arr = m_viz.getData();
    if (!arr.empty())
        msImpl(arr, 0, static_cast<int>(arr.size()) - 1);

    if (!m_cancelled)
        m_viz.markSortedRange(0, static_cast<int>(arr.size()) - 1);
    renderFrame();
}

void AnimatedSorter::msMerge(std::vector<int>& arr, int lo, int mid, int hi) {
    std::vector<int> left(arr.begin() + lo, arr.begin() + mid + 1);
    std::vector<int> right(arr.begin() + mid + 1, arr.begin() + hi + 1);

    int i = 0, j = 0, k = lo;

    while (i < static_cast<int>(left.size()) && j < static_cast<int>(right.size()) && !m_cancelled) {
        // Show comparison between the two merge pointers
        m_viz.setCompare(lo + i, mid + 1 + j);
        renderFrame();
        if (m_cancelled) return;

        if (left[i] <= right[j]) {
            arr[k] = left[i++];
        } else {
            arr[k] = right[j++];
        }

        // Show placement
        m_viz.setSwap(k, k);
        renderFrame();
        ++k;
    }

    while (i < static_cast<int>(left.size()) && !m_cancelled) {
        arr[k] = left[i++];
        m_viz.setSwap(k, k);
        renderFrame();
        ++k;
    }

    while (j < static_cast<int>(right.size()) && !m_cancelled) {
        arr[k] = right[j++];
        m_viz.setSwap(k, k);
        renderFrame();
        ++k;
    }

    m_viz.clearActiveHighlights();
}

void AnimatedSorter::msImpl(std::vector<int>& arr, int lo, int hi) {
    if (lo < hi && !m_cancelled) {
        int mid = lo + (hi - lo) / 2;
        msImpl(arr, lo, mid);
        msImpl(arr, mid + 1, hi);
        msMerge(arr, lo, mid, hi);
    }
}

// ═══════════════════════════════════════════════════════════════════
//  HEAP SORT (animated)
// ═══════════════════════════════════════════════════════════════════

void AnimatedSorter::heapSort() {
    m_cancelled = false;
    m_viz.clearHighlights();
    auto& arr = m_viz.getData();
    int n = static_cast<int>(arr.size());

    // Build max-heap
    for (int i = n / 2 - 1; i >= 0 && !m_cancelled; --i)
        hsHeapify(arr, n, i);

    // Extract elements
    for (int i = n - 1; i > 0 && !m_cancelled; --i) {
        m_viz.setSwap(0, i);
        std::swap(arr[0], arr[i]);
        renderFrame();
        if (m_cancelled) return;

        // Element i is now in final position
        m_viz.markSorted(i);
        m_viz.clearActiveHighlights();

        hsHeapify(arr, i, 0);
    }

    // First element is also sorted
    if (!m_cancelled)
        m_viz.markSorted(0);
    m_viz.markSortedRange(0, n - 1);
    renderFrame();
}

void AnimatedSorter::hsHeapify(std::vector<int>& arr, int n, int i) {
    if (m_cancelled) return;

    int largest = i;
    int l = 2 * i + 1;
    int r = 2 * i + 2;

    if (l < n) {
        m_viz.setCompare(l, largest);
        renderFrame();
        if (m_cancelled) return;
        if (arr[l] > arr[largest]) largest = l;
    }
    if (r < n) {
        m_viz.setCompare(r, largest);
        renderFrame();
        if (m_cancelled) return;
        if (arr[r] > arr[largest]) largest = r;
    }
    if (largest != i) {
        m_viz.setSwap(i, largest);
        std::swap(arr[i], arr[largest]);
        renderFrame();
        if (m_cancelled) return;

        m_viz.clearActiveHighlights();
        hsHeapify(arr, n, largest);
    }
}
