#include <SFML/Graphics.hpp>
#include <optional>
#include <vector>
#include <string>
#include <sstream>
#include <algorithm>
#include <cmath>
#include <random>
#include <ctime>

using namespace std;

// ================= WINDOW =================
const unsigned int W = 1200;
const unsigned int H = 750;

// ================= DARK THEME COLORS =================
const sf::Color BG           (10,  14,  23);
const sf::Color CARD         (18,  24,  38);
const sf::Color CARD_BORDER  (30,  41,  59);
const sf::Color ACCENT       (59, 130, 246);
const sf::Color ACCENT_HOVER (96, 165, 250);
const sf::Color TEXT_PRIMARY (226, 232, 240);
const sf::Color TEXT_MUTED   (148, 163, 184);
const sf::Color HIGHLIGHT    (251, 191, 36);
const sf::Color SORTED_COLOR (52, 211, 153);
const sf::Color BAR_COLOR    (59, 130, 246);
const sf::Color BAR_ALT      (37,  99, 235);

// ================= APP DATA =================
vector<int> arr = {10, 10, 49, 87, 45, 68, 81, 47, 97, 18, 23, 95, 91};
vector<int> originalArr = arr;
vector<vector<int>> frames;
vector<pair<int,int>> highlightFrames;

string input = "10,10,49,87,45,68,81,47,97,18,23,95,91";
string selected = "Bubble Sort";

int frameIndex = 0;
int comparisons = 0;
int swaps = 0;

bool inputActive = false;
bool inputStarted = false;
bool sorting = false;
bool completed = false;

float animationDelay = 0.06f;
sf::Clock animationClock;

// ================= HELPERS =================
void drawRoundedRect(sf::RenderWindow& window,
                     float x, float y, float w, float h,
                     float radius, sf::Color fill, sf::Color outline = sf::Color::Transparent,
                     float outlineThick = 1.5f)
{
    sf::CircleShape corner(radius);
    corner.setFillColor(fill);
    corner.setOutlineColor(sf::Color::Transparent);

    corner.setPosition({x, y});
    window.draw(corner);
    corner.setPosition({x + w - 2 * radius, y});
    window.draw(corner);
    corner.setPosition({x, y + h - 2 * radius});
    window.draw(corner);
    corner.setPosition({x + w - 2 * radius, y + h - 2 * radius});
    window.draw(corner);

    sf::RectangleShape r1({w - 2 * radius, h});
    r1.setFillColor(fill);
    r1.setPosition({x + radius, y});
    window.draw(r1);

    sf::RectangleShape r2({w, h - 2 * radius});
    r2.setFillColor(fill);
    r2.setPosition({x, y + radius});
    window.draw(r2);

    if (outlineThick > 0.f && outline.a > 0) {
        sf::RectangleShape outRect({w, h});
        outRect.setPosition({x, y});
        outRect.setFillColor(sf::Color::Transparent);
        outRect.setOutlineThickness(outlineThick);
        outRect.setOutlineColor(outline);
        window.draw(outRect);
    }
}

void drawText(sf::RenderWindow& window, sf::Font& font,
              const string& value, unsigned int size,
              float x, float y, sf::Color color = TEXT_PRIMARY,
              bool bold = false)
{
    sf::Text t(font, value, size);
    t.setFillColor(color);
    if (bold) t.setStyle(sf::Text::Bold);
    t.setPosition({x, y});
    window.draw(t);
}

void drawButton(sf::RenderWindow& window, sf::Font& font,
                const string& label, float x, float y,
                float width, float height,
                bool active = false, bool primary = false,
                bool hovered = false, bool disabled = false)
{
    sf::Color fill, outlineCol, textCol;

    if (disabled) {
        fill = sf::Color(30, 41, 59);
        outlineCol = CARD_BORDER;
        textCol = TEXT_MUTED;
    }
    else if (primary) {
        fill = hovered ? ACCENT_HOVER : ACCENT;
        outlineCol = ACCENT;
        textCol = sf::Color::White;
    }
    else if (active) {
        fill = ACCENT;
        outlineCol = ACCENT;
        textCol = sf::Color::White;
    }
    else {
        fill = hovered ? sf::Color(30, 41, 59) : CARD;
        outlineCol = CARD_BORDER;
        textCol = TEXT_PRIMARY;
    }

    drawRoundedRect(window, x, y, width, height, 8.f, fill, outlineCol, 1.5f);

    sf::Text t(font, label, 13);
    t.setFillColor(textCol);
    t.setStyle(sf::Text::Bold);

    sf::FloatRect bounds = t.getLocalBounds();
    t.setPosition({
        x + (width  - bounds.size.x) / 2.f - bounds.position.x,
        y + (height - bounds.size.y) / 2.f - bounds.position.y
    });
    window.draw(t);
}

bool inside(float mx, float my, float x, float y, float width, float height)
{
    return mx >= x && mx <= x + width && my >= y && my <= y + height;
}

// ================= SORTING FRAMES =================
void saveFrame(const vector<int>& a, int i1 = -1, int i2 = -1)
{
    frames.push_back(a);
    highlightFrames.push_back({i1, i2});
}

// ================= 5 MAIN SORTING ALGORITHMS =================
void bubbleSort(vector<int>& a)
{
    for (int i = 0; i < (int)a.size() - 1; i++) {
        bool changed = false;
        for (int j = 0; j < (int)a.size() - i - 1; j++) {
            comparisons++;
            saveFrame(a, j, j + 1);
            if (a[j] > a[j + 1]) {
                swap(a[j], a[j + 1]);
                swaps++;
                saveFrame(a, j, j + 1);
                changed = true;
            }
        }
        if (!changed) break;
    }
}

void selectionSort(vector<int>& a)
{
    for (int i = 0; i < (int)a.size() - 1; i++) {
        int smallest = i;
        for (int j = i + 1; j < (int)a.size(); j++) {
            comparisons++;
            saveFrame(a, smallest, j);
            if (a[j] < a[smallest]) smallest = j;
        }
        if (smallest != i) {
            swap(a[i], a[smallest]);
            swaps++;
            saveFrame(a, i, smallest);
        }
    }
}

void insertionSort(vector<int>& a)
{
    for (int i = 1; i < (int)a.size(); i++) {
        int key = a[i];
        int j = i - 1;
        while (j >= 0) {
            comparisons++;
            saveFrame(a, j, j + 1);
            if (a[j] > key) {
                a[j + 1] = a[j];
                j--;
                saveFrame(a, j + 1, j + 2);
            } else break;
        }
        a[j + 1] = key;
        saveFrame(a, j + 1, -1);
    }
}

void mergeSort(vector<int>& a, int left, int right)
{
    if (left >= right) return;
    int mid = left + (right - left) / 2;
    mergeSort(a, left, mid);
    mergeSort(a, mid + 1, right);

    vector<int> temp;
    int i = left, j = mid + 1;
    while (i <= mid && j <= right) {
        comparisons++;
        if (a[i] <= a[j]) temp.push_back(a[i++]);
        else              temp.push_back(a[j++]);
    }
    while (i <= mid)  temp.push_back(a[i++]);
    while (j <= right) temp.push_back(a[j++]);
    for (int k = 0; k < (int)temp.size(); k++)
        a[left + k] = temp[k];
    saveFrame(a, left, right);
}

int partitionArray(vector<int>& a, int low, int high)
{
    int pivot = a[high];
    int i = low - 1;
    for (int j = low; j < high; j++) {
        comparisons++;
        saveFrame(a, j, high);
        if (a[j] <= pivot) {
            i++;
            if (i != j) {
                swap(a[i], a[j]);
                swaps++;
                saveFrame(a, i, j);
            }
        }
    }
    if (i + 1 != high) {
        swap(a[i + 1], a[high]);
        swaps++;
    }
    saveFrame(a, i + 1, high);
    return i + 1;
}

void quickSort(vector<int>& a, int low, int high)
{
    if (low < high) {
        int p = partitionArray(a, low, high);
        quickSort(a, low, p - 1);
        quickSort(a, p + 1, high);
    }
}

// ================= LOAD / RANDOMIZE / START =================
bool loadArray()
{
    vector<int> temp;
    stringstream ss(input);
    string part;
    try {
        while (getline(ss, part, ',')) {
            size_t first = part.find_first_not_of(" \t");
            if (first == string::npos) continue;          // skip empty parts
            size_t last = part.find_last_not_of(" \t");
            part = part.substr(first, last - first + 1);
            if (part.empty()) continue;

            size_t used = 0;
            int value = stoi(part, &used);
            if (used != part.size() || value < 1 || value > 100) return false;
            temp.push_back(value);
        }
    } catch (...) { return false; }

    if (temp.empty() || temp.size() > 25) return false;

    arr = temp;
    originalArr = temp;
    frames.clear();
    highlightFrames.clear();
    frameIndex = 0;
    comparisons = 0;
    swaps = 0;
    sorting = false;
    completed = false;
    return true;
}

void randomizeArray()
{
    static mt19937 rng((unsigned)time(nullptr));
    uniform_int_distribution<int> dist(5, 100);
    int count = 10 + rng() % 6;

    arr.clear();
    for (int i = 0; i < count; i++)
        arr.push_back(dist(rng));
    originalArr = arr;

    input = "";
    for (int i = 0; i < (int)arr.size(); i++) {
        if (i > 0) input += ",";
        input += to_string(arr[i]);
    }

    frames.clear();
    highlightFrames.clear();
    frameIndex = 0;
    comparisons = 0;
    swaps = 0;
    sorting = false;
    completed = false;
}

void startSort()
{
    // Always try to load the current input first
    loadArray();

    frames.clear();
    highlightFrames.clear();
    frameIndex = 0;
    comparisons = 0;
    swaps = 0;
    completed = false;

    vector<int> a = arr;
    saveFrame(a);

    if (selected == "Bubble Sort")         bubbleSort(a);
    else if (selected == "Selection Sort") selectionSort(a);
    else if (selected == "Insertion Sort") insertionSort(a);
    else if (selected == "Merge Sort")     mergeSort(a, 0, (int)a.size() - 1);
    else if (selected == "Quick Sort")     quickSort(a, 0, (int)a.size() - 1);

    if (frames.empty() || frames.back() != a)
        saveFrame(a);

    sorting = frames.size() > 1;

    if (sorting) {
        animationClock.restart();
    } else {
        arr = a;
        completed = true;
    }
}

// ================= DRAW BARS =================
void drawBars(sf::RenderWindow& window, sf::Font& font)
{
    const vector<int>& a = frames.empty() ? arr : frames[frameIndex];
    pair<int,int> hl = (frameIndex < (int)highlightFrames.size())
                        ? highlightFrames[frameIndex]
                        : make_pair(-1, -1);

    float left   = 360.f;
    float top    = 110.f;
    float areaW  = 780.f;
    float areaH  = 380.f;
    float baseline = top + areaH;

    int maxValue = 1;
    for (int v : a) maxValue = max(maxValue, v);

    float gap = a.size() > 15 ? 4.f : 9.f;
    float barWidth = (areaW - gap * ((int)a.size() - 1)) / max(1, (int)a.size());

    for (int i = 0; i < (int)a.size(); i++) {
        float barHeight = max(10.f, (float)a[i] * (areaH - 35.f) / maxValue);
        float x = left + i * (barWidth + gap);
        float y = baseline - barHeight;

        sf::Color barColor;
        if (completed)
            barColor = SORTED_COLOR;
        else if (i == hl.first || i == hl.second)
            barColor = HIGHLIGHT;
        else
            barColor = (i % 2 == 0) ? BAR_COLOR : BAR_ALT;

        sf::RectangleShape bar({barWidth, barHeight});
        bar.setPosition({x, y});
        bar.setFillColor(barColor);
        window.draw(bar);

        // Value under the bar
        if (barWidth >= 16.f) {
            sf::Text val(font, to_string(a[i]), 12);
            val.setFillColor(TEXT_MUTED);
            sf::FloatRect b = val.getLocalBounds();
            val.setPosition({
                x + (barWidth - b.size.x) / 2.f - b.position.x,
                baseline + 6.f
            });
            window.draw(val);
        }
    }
}

// ================= DRAW UI =================
void drawUI(sf::RenderWindow& window, sf::Font& font, float mx, float my)
{
    window.clear(BG);

    // Title
    drawText(window, font, "Sorting Algorithm Visualizer", 32, 380, 22, ACCENT, true);

    // ===== LEFT PANEL =====
    drawRoundedRect(window, 25, 70, 280, 640, 16.f, CARD, CARD_BORDER, 1.5f);

    // Input field
    drawRoundedRect(window, 45, 100, 240, 42, 8.f,
                    inputActive ? sf::Color(30, 41, 59) : sf::Color(15, 23, 42),
                    inputActive ? ACCENT : CARD_BORDER, 1.5f);

    string displayInput = input;
    if (displayInput.size() > 26) displayInput = displayInput.substr(0, 23) + "...";
    drawText(window, font, displayInput + (inputActive ? "|" : ""), 14, 55, 110, TEXT_PRIMARY);

    // Randomize
    drawButton(window, font, "Randomize", 45, 160, 240, 44, false, true,
               inside(mx, my, 45, 160, 240, 44));

    // Speed
    drawText(window, font, "Speed", 13, 55, 230, TEXT_MUTED);

    drawButton(window, font, "Slow",   45, 255, 70, 36,
               animationDelay >= 0.1f, false, inside(mx, my, 45, 255, 70, 36));
    drawButton(window, font, "Medium", 125, 255, 80, 36,
               animationDelay < 0.1f && animationDelay > 0.025f, false,
               inside(mx, my, 125, 255, 80, 36));
    drawButton(window, font, "Fast",   215, 255, 70, 36,
               animationDelay <= 0.025f, false, inside(mx, my, 215, 255, 70, 36));

    // Start / Pause
    drawButton(window, font, "Start", 45, 320, 110, 44, false, true,
               inside(mx, my, 45, 320, 110, 44));
    drawButton(window, font, "Pause", 165, 320, 120, 44, false, false,
               inside(mx, my, 165, 320, 120, 44), !sorting && frameIndex == 0);

    // Stats box
    drawRoundedRect(window, 45, 400, 240, 100, 10.f, sf::Color(15, 23, 42), CARD_BORDER, 1.f);
    drawText(window, font, "Comparisons: ", 14, 60, 425, TEXT_MUTED);
    drawText(window, font, to_string(comparisons), 16, 180, 423,
             comparisons > 0 ? ACCENT : TEXT_PRIMARY, true);

    drawText(window, font, "Swaps: ", 14, 60, 465, TEXT_MUTED);
    drawText(window, font, to_string(swaps), 16, 130, 463,
             swaps > 0 ? SORTED_COLOR : TEXT_PRIMARY, true);

    // ===== MAIN CARD =====
    drawRoundedRect(window, 325, 70, 850, 640, 16.f, CARD, CARD_BORDER, 1.5f);

    drawBars(window, font);

    // ===== 5 ALGORITHM BUTTONS =====
    string algorithms[] = {
        "Bubble Sort", "Quick Sort", "Merge Sort", "Insertion Sort", "Selection Sort"
    };

    float startX = 360.f;
    float btnW = 145.f;
    float gap = 12.f;

    for (int i = 0; i < 5; i++) {
        float bx = startX + i * (btnW + gap);
        drawButton(window, font, algorithms[i], bx, 560, btnW, 42,
                   selected == algorithms[i], false,
                   inside(mx, my, bx, 560, btnW, 42));
    }

    window.display();
}

// ================= MAIN =================
int main()
{
    sf::Font font;
    if (!font.openFromFile("C:/Windows/Fonts/arial.ttf") &&
        !font.openFromFile("/usr/share/fonts/truetype/dejavu/DejaVuSans.ttf") &&
        !font.openFromFile("/System/Library/Fonts/Helvetica.ttc"))
    {
        return 1;
    }

    sf::RenderWindow window(sf::VideoMode({W, H}), "Sorting Algorithm Visualizer");
    window.setFramerateLimit(60);

    float mx = 0, my = 0;

    while (window.isOpen()) {
        while (const optional event = window.pollEvent()) {
            if (event->is<sf::Event::Closed>())
                window.close();

            if (const auto* moved = event->getIf<sf::Event::MouseMoved>()) {
                mx = (float)moved->position.x;
                my = (float)moved->position.y;
            }

            if (const auto* key = event->getIf<sf::Event::KeyPressed>()) {
                if (key->code == sf::Keyboard::Key::Escape)
                    inputActive = false;

                if (inputActive && key->code == sf::Keyboard::Key::Backspace && !input.empty())
                    input.pop_back();

                // Press Enter → load the new values immediately
                if (inputActive && key->code == sf::Keyboard::Key::Enter) {
                    loadArray();
                }
            }

            if (const auto* typed = event->getIf<sf::Event::TextEntered>()) {
                if (inputActive && typed->unicode >= 32 && typed->unicode <= 126 && input.size() < 120)
                    input += static_cast<char>(typed->unicode);
            }

            if (const auto* mouse = event->getIf<sf::Event::MouseButtonPressed>()) {
                if (mouse->button != sf::Mouse::Button::Left) continue;

                float cx = (float)mouse->position.x;
                float cy = (float)mouse->position.y;

                // Click on input box
                if (inside(cx, cy, 45, 100, 240, 42)) {
                    inputActive = true;
                    if (!inputStarted) {
                        input.clear();
                        inputStarted = true;
                    }
                } else {
                    inputActive = false;
                }

                // Randomize
                if (inside(cx, cy, 45, 160, 240, 44))
                    randomizeArray();

                // Speed
                if (inside(cx, cy, 45, 255, 70, 36))  animationDelay = 0.15f;
                if (inside(cx, cy, 125, 255, 80, 36)) animationDelay = 0.06f;
                if (inside(cx, cy, 215, 255, 70, 36)) animationDelay = 0.02f;

                // Start  → also loads the current input
                if (inside(cx, cy, 45, 320, 110, 44))
                    startSort();

                // Pause / Resume
                if (inside(cx, cy, 165, 320, 120, 44)) {
                    if (sorting) {
                        sorting = false;
                    } else if (!completed && !frames.empty() && frameIndex + 1 < (int)frames.size()) {
                        sorting = true;
                        animationClock.restart();
                    }
                }

                // Algorithm buttons
                string algorithms[] = {
                    "Bubble Sort", "Quick Sort", "Merge Sort", "Insertion Sort", "Selection Sort"
                };
                for (int i = 0; i < 5; i++) {
                    float bx = 360.f + i * (145.f + 12.f);
                    if (inside(cx, cy, bx, 560, 145, 42))
                        selected = algorithms[i];
                }
            }
        }

        // Animation
        if (sorting && animationClock.getElapsedTime().asSeconds() >= animationDelay) {
            animationClock.restart();
            if (frameIndex + 1 < (int)frames.size()) {
                frameIndex++;
            } else {
                sorting = false;
                completed = true;
                arr = frames.back();
            }
        }

        drawUI(window, font, mx, my);
    }

    return 0;
}