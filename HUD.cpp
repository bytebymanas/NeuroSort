#include "HUD.h"
#include <sstream>
#include <iomanip>

// ── Consistent colour palette ───────────────────────────────────────
namespace Palette {
    const sf::Color bg        (18,  18,  28, 230);
    const sf::Color surface   (25,  28,  40, 220);
    const sf::Color accent    (60, 180, 255);         // cyan-blue
    const sf::Color accentDim (60, 180, 255,  60);
    const sf::Color success   (80, 220, 110);
    const sf::Color warning   (255, 185, 50);
    const sf::Color error     (255,  90, 70);
    const sf::Color textHi    (225, 230, 240);
    const sf::Color textMid   (140, 150, 170);
    const sf::Color textLo    (80,  90, 110);
}

bool HUD::load(const std::string& fontPath) {
    return m_font.loadFromFile(fontPath);
}

void HUD::setAlgorithm(const std::string& name) { m_algorithm = name; }
void HUD::setStatus(const std::string& status)   { m_status = status; }
void HUD::setSpeed(int delayMs)                   { m_speed = delayMs; }
void HUD::setElementCount(int n)                  { m_elements = n; }

void HUD::setMetrics(double timeMs, long long comps, long long swaps, bool stable) {
    m_hasMetrics = true;
    m_timeMs     = timeMs;
    m_comps      = comps;
    m_swaps      = swaps;
    m_stable     = stable;
}

void HUD::clearMetrics() {
    m_hasMetrics = false;
    m_timeMs     = 0.0;
    m_comps      = 0;
    m_swaps      = 0;
    m_stable     = false;
}

void HUD::setComparisonResults(const std::vector<CompResult>& results) {
    m_hasComparison = true;
    m_compResults   = results;
    m_hasMetrics    = false;
}

void HUD::clearComparison() {
    m_hasComparison = false;
    m_compResults.clear();
}

sf::Text HUD::makeText(const std::string& str, unsigned size,
                        sf::Color color, float x, float y) const {
    sf::Text t;
    t.setFont(m_font);
    t.setString(str);
    t.setCharacterSize(size);
    t.setFillColor(color);
    t.setPosition(x, y);
    return t;
}

// ── Single-sort metrics panel ───────────────────────────────────────

void HUD::drawSingleMetrics(sf::RenderTarget& target, float W) const {
    const float pw = 250.f;
    const float ph = 160.f;
    const float px = W - pw - 20.f;
    const float py = 52.f;
    const float pad = 14.f;

    // Background
    sf::RectangleShape bg(sf::Vector2f(pw, ph));
    bg.setPosition(px, py);
    bg.setFillColor(Palette::surface);
    bg.setOutlineColor(Palette::accentDim);
    bg.setOutlineThickness(1.f);
    target.draw(bg);

    // Title
    target.draw(makeText("METRICS", 13, Palette::accent,
                          px + pad, py + pad - 4.f));

    // Divider
    sf::RectangleShape div(sf::Vector2f(pw - pad * 2.f, 1.f));
    div.setPosition(px + pad, py + 32.f);
    div.setFillColor(Palette::accentDim);
    target.draw(div);

    const float lx = px + pad + 2.f;
    const float vx = px + 140.f;
    float ry = py + 42.f;
    const float rh = 26.f;

    // Time
    std::ostringstream ts;
    ts << std::fixed << std::setprecision(4) << m_timeMs << " ms";
    target.draw(makeText("Time", 12, Palette::textMid, lx, ry));
    target.draw(makeText(ts.str(), 12, Palette::textHi, vx, ry));
    ry += rh;

    // Comparisons
    std::ostringstream cs;
    cs << m_comps;
    target.draw(makeText("Comparisons", 12, Palette::textMid, lx, ry));
    target.draw(makeText(cs.str(), 12, Palette::textHi, vx, ry));
    ry += rh;

    // Swaps
    std::ostringstream ss;
    ss << m_swaps;
    target.draw(makeText("Swaps", 12, Palette::textMid, lx, ry));
    target.draw(makeText(ss.str(), 12, Palette::textHi, vx, ry));
    ry += rh;

    // Stability
    sf::Color sc = m_stable ? Palette::success : Palette::error;
    target.draw(makeText("Stable", 12, Palette::textMid, lx, ry));
    target.draw(makeText(m_stable ? "Yes" : "No", 12, sc, vx, ry));
}

// ── Comparison summary panel ────────────────────────────────────────

void HUD::drawComparisonPanel(sf::RenderTarget& target, float W) const {
    const int count = static_cast<int>(m_compResults.size());
    if (count == 0) return;

    const float pw = 580.f;
    const float pad = 16.f;
    const float titleH = 40.f;
    const float colH = 28.f;
    const float rowH = 30.f;
    const float ph = titleH + colH + rowH * count + pad;
    const float px = (W - pw) / 2.f;
    const float py = 52.f;

    // Background
    sf::RectangleShape bg(sf::Vector2f(pw, ph));
    bg.setPosition(px, py);
    bg.setFillColor(Palette::surface);
    bg.setOutlineColor(Palette::accentDim);
    bg.setOutlineThickness(1.f);
    target.draw(bg);

    // Title
    target.draw(makeText("COMPARISON RESULTS", 14, Palette::accent,
                          px + pad, py + pad - 4.f));

    // Title divider
    sf::RectangleShape div1(sf::Vector2f(pw - pad * 2.f, 1.f));
    div1.setPosition(px + pad, py + titleH - 4.f);
    div1.setFillColor(Palette::accentDim);
    target.draw(div1);

    // Column x-positions
    const float c0 = px + pad + 4.f;     // Algorithm
    const float c1 = px + 160.f;         // Time
    const float c2 = px + 280.f;         // Comps
    const float c3 = px + 390.f;         // Swaps
    const float c4 = px + 495.f;         // Stable

    // Column headers
    float chy = py + titleH;
    target.draw(makeText("ALGORITHM", 11, Palette::textLo, c0, chy));
    target.draw(makeText("TIME (ms)",  11, Palette::textLo, c1, chy));
    target.draw(makeText("COMPS",      11, Palette::textLo, c2, chy));
    target.draw(makeText("SWAPS",      11, Palette::textLo, c3, chy));
    target.draw(makeText("STABLE",     11, Palette::textLo, c4, chy));

    // Header divider
    sf::RectangleShape div2(sf::Vector2f(pw - pad * 2.f, 1.f));
    div2.setPosition(px + pad, chy + colH - 6.f);
    div2.setFillColor(sf::Color(50, 60, 80, 100));
    target.draw(div2);

    // Data rows
    float ry = chy + colH;
    for (int i = 0; i < count; ++i) {
        const auto& r = m_compResults[i];

        // Highlight strip for fastest
        if (r.fastest) {
            sf::RectangleShape strip(sf::Vector2f(pw - 6.f, rowH - 2.f));
            strip.setPosition(px + 3.f, ry);
            strip.setFillColor(sf::Color(80, 220, 110, 22));
            target.draw(strip);
        }

        sf::Color nc = r.fastest ? Palette::success : Palette::textHi;
        sf::Color vc = r.fastest ? sf::Color(190, 240, 200) : Palette::textMid;

        // Name
        std::string label = r.fastest ? ("> " + r.name) : ("  " + r.name);
        target.draw(makeText(label, 12, nc, c0, ry + 4.f));

        // Time
        std::ostringstream ts;
        ts << std::fixed << std::setprecision(4) << r.timeMs;
        target.draw(makeText(ts.str(), 12, vc, c1, ry + 4.f));

        // Comps
        std::ostringstream cs;
        cs << r.comps;
        target.draw(makeText(cs.str(), 12, vc, c2, ry + 4.f));

        // Swaps
        std::ostringstream ss;
        ss << r.swaps;
        target.draw(makeText(ss.str(), 12, vc, c3, ry + 4.f));

        // Stable
        sf::Color sc = r.stable ? Palette::success : Palette::error;
        target.draw(makeText(r.stable ? "Yes" : "No", 12, sc, c4, ry + 4.f));

        ry += rowH;
    }
}

// ── Main draw ───────────────────────────────────────────────────────

void HUD::draw(sf::RenderTarget& target) const {
    const float W = static_cast<float>(target.getSize().x);
    const float H = static_cast<float>(target.getSize().y);

    // ── Top bar ─────────────────────────────────────────────────────
    sf::RectangleShape topBar(sf::Vector2f(W, 40.f));
    topBar.setFillColor(Palette::bg);
    target.draw(topBar);

    // Title
    target.draw(makeText("SMART SORTING STUDIO", 15,
                          Palette::success, 16.f, 10.f));

    // Status
    sf::Color statusClr = Palette::textMid;
    if (m_status == "SORTING..." || m_status == "COMPARING...")
        statusClr = Palette::warning;
    else if (m_status == "DONE")
        statusClr = Palette::success;

    target.draw(makeText(m_status, 13, statusClr, 240.f, 12.f));

    // Info (right-aligned)
    std::ostringstream info;
    info << "Speed " << m_speed << " ms    Elements " << m_elements;
    sf::Text infoText = makeText(info.str(), 12, Palette::textLo, 0.f, 13.f);
    float tw = infoText.getLocalBounds().width;
    infoText.setPosition(W - tw - 16.f, 13.f);
    target.draw(infoText);

    // ── Bottom bar ──────────────────────────────────────────────────
    sf::RectangleShape botBar(sf::Vector2f(W, 38.f));
    botBar.setPosition(0.f, H - 38.f);
    botBar.setFillColor(Palette::bg);
    target.draw(botBar);

    // Selected algorithm
    target.draw(makeText("ALGO", 11, Palette::textLo, 16.f, H - 29.f));
    target.draw(makeText(m_algorithm, 13, Palette::accent, 60.f, H - 30.f));

    // Controls (right-aligned, compact)
    std::string hint = "[1/2/3] Select   [ENTER] Sort   [C] Compare   [R] Reset   [+/-] Speed";
    sf::Text hintText = makeText(hint, 11, Palette::textLo, 0.f, H - 28.f);
    float hw = hintText.getLocalBounds().width;
    hintText.setPosition(W - hw - 16.f, H - 28.f);
    target.draw(hintText);

    // ── Overlay panels ──────────────────────────────────────────────
    if (m_hasComparison) {
        drawComparisonPanel(target, W);
    } else if (m_hasMetrics) {
        drawSingleMetrics(target, W);
    }
}
