// =============================================================================
// MAD CAT - SFML 3.1.0
// Pixel Art Sprites | Texture Cache | Font Singleton
// =============================================================================
#include <SFML/Graphics.hpp>
#include <string>
#include <vector>
#include <map>
#include <memory>
#include <cmath>
#include <algorithm>
#include <random>
#include <iostream>

namespace VirtualCat {

    using Vec2 = sf::Vector2f;
    using PixelGrid = std::vector<std::string>;

    // =============================================================================
    // FONT SINGLETON
    // =============================================================================
    class FontManager {
    public:
        static sf::Font& Get() {
            static FontManager instance;
            return instance.font;
        }
    private:
        FontManager() {
            if (!font.openFromFile("assets/fonts/pixel.ttf")) {
                if (!font.openFromFile("C:/Windows/Fonts/arial.ttf")) {
                    font.openFromFile("C:/Windows/Fonts/segoeui.ttf");
                }
            }
        }
        sf::Font font;
    };

    // =============================================================================
    // TEXTURE CACHE
    // =============================================================================
    class TextureCache {
    public:
        static TextureCache& Instance() {
            static TextureCache cache;
            return cache;
        }

        sf::Texture& Get(const PixelGrid& grid, int scale, sf::Color fg, sf::Color bg) {
            std::string key;
            for (auto& row : grid) key += row;
            key += "_" + std::to_string(scale) + "_" + std::to_string(fg.toInteger()) + "_" + std::to_string(bg.toInteger());

            auto it = cache.find(key);
            if (it != cache.end()) return *it->second;

            auto tex = std::make_unique<sf::Texture>(CreateTexture(grid, scale, fg, bg));
            sf::Texture& ref = *tex;
            cache[key] = std::move(tex);
            return ref;
        }

        void Clear() { cache.clear(); }

    private:
        sf::Texture CreateTexture(const PixelGrid& grid, int scale, sf::Color fg, sf::Color bg) {
            int w = grid.empty() ? 0 : (int)grid[0].size();
            int h = (int)grid.size();
            sf::Image img;
            img.resize(sf::Vector2u(w * scale, h * scale), bg);

            for (int y = 0; y < h; y++) {
                for (int x = 0; x < w && x < (int)grid[y].size(); x++) {
                    if (grid[y][x] == 'X') {
                        for (int sy = 0; sy < scale; sy++)
                            for (int sx = 0; sx < scale; sx++)
                                img.setPixel(sf::Vector2u(x * scale + sx, y * scale + sy), fg);
                    }
                    else if (grid[y][x] == 'O') {
                        for (int sy = 0; sy < scale; sy++)
                            for (int sx = 0; sx < scale; sx++)
                                img.setPixel(sf::Vector2u(x * scale + sx, y * scale + sy), sf::Color::White);
                    }
                    else if (grid[y][x] == 'R') {
                        for (int sy = 0; sy < scale; sy++)
                            for (int sx = 0; sx < scale; sx++)
                                img.setPixel(sf::Vector2u(x * scale + sx, y * scale + sy), sf::Color(255, 100, 100));
                    }
                }
            }
            sf::Texture texture;
            texture.loadFromImage(img);
            texture.setSmooth(false);
            return texture;
        }

        std::map<std::string, std::unique_ptr<sf::Texture>> cache;
    };

    // =============================================================================
    // CAT SPRITES - Pixel Art
    // =============================================================================

    PixelGrid SpriteEgg() {
        return {
            "    ........    ",
            "  ..XXXXXXXX..  ",
            " .XXXXXXXXXXXX. ",
            ".XXXXXXXXXXXXXX.",
            ".XXXXXXXXXXXXXX.",
            ".XXXXXXXXXXXXXX.",
            ".XXXXXXXXXXXXXX.",
            ".XXXXXXXXXXXXXX.",
            ".XXXXXXXXXXXXXX.",
            ".XXXXXXXXXXXXXX.",
            ".XXXXXXXXXXXXXX.",
            " .XXXXXXXXXXXX. ",
            " .XXXXXXXXXXXX. ",
            "  ..XXXXXXXX..  ",
            "    ........    ",
            "                ",
        };
    }

    PixelGrid SpriteBaby() {
        return {
            "                ",
            "      XXXX      ",
            "    XX....XX    ",
            "   X........X   ",
            "  X..XX..XX..X  ",
            "  X..XX..XX..X  ",
            "  X..........X  ",
            "  X.XXXXXXXX.X  ",
            "  X.X.O..O.X.X  ",
            "  X.XXXXXXXX.X  ",
            "   X........X   ",
            "   XX.XXXX.XX   ",
            "    X.XXXX.X    ",
            "     XXXXXX     ",
            "      ....      ",
            "                ",
        };
    }

    PixelGrid SpriteChild() {
        return {
            "                ",
            "   XX      XX   ",
            "   XX      XX   ",
            "    X.....X     ",
            "    X.....X     ",
            "   X........X   ",
            "  X..XX..XX..X  ",
            "  X..XX..XX..X  ",
            "  X..........X  ",
            "  X.X.O..O.X.X  ",
            "  X.XXXXXXXX.X  ",
            "   X........X   ",
            "    X.XXXX.X    ",
            "     XXXXXX     ",
            "      ....      ",
            "                ",
        };
    }

    PixelGrid SpriteAdult() {
        return {
            "                ",
            "  XX        XX  ",
            "  XX        XX  ",
            "   X........X   ",
            "   X........X   ",
            "  X..........X  ",
            " X..XX....XX..X ",
            " X..XX....XX..X ",
            " X............X ",
            " X.X.O....O.X.X ",
            " X.XXXXXXXXXX.X ",
            "  X..........X  ",
            "   XX.XXXX.XX   ",
            "    X.XXXX.X    ",
            "     XXXXXX     ",
            "      ....      ",
        };
    }

    PixelGrid SpriteSick() {
        return {
            "                ",
            "                ",
            "                ",
            "   XXXXXXXXXX   ",
            "  X..........X  ",
            " X..XX....XX..X ",
            " X..XX....XX..X ",
            " X............X ",
            " X.X.X....X.X.X ",
            " X.XXXXXXXXXX.X ",
            "  X..........X  ",
            "   X........X   ",
            "    X.XXXX.X    ",
            "     XXXXXX     ",
            "      ....      ",
            "                ",
        };
    }

    PixelGrid SpriteSleep() {
        return {
            "                ",
            "                ",
            "                ",
            "   XXXXXXXXXX   ",
            "  X..........X  ",
            " X..XX....XX..X ",
            " X..XX....XX..X ",
            " X............X ",
            " X.X.----..X.X  ",
            " X.XXXXXXXX.X   ",
            "  X........X    ",
            "   X......X     ",
            "    X.XXX.X     ",
            "     XXXXX      ",
            "      ...       ",
            "                ",
        };
    }

    PixelGrid SpriteSkull() {
        return {
            "                ",
            "      XXXX      ",
            "    XX....XX    ",
            "   X........X   ",
            "  X..XX..XX..X  ",
            "  X..XX..XX..X  ",
            "  X..........X  ",
            "  X.XXXXXXXX.X  ",
            "  X.X......X.X  ",
            "  X.XXXXXXXX.X  ",
            "   X........X   ",
            "    X.XXXX.X    ",
            "     XXXXXX     ",
            "      XXXX      ",
            "       XX       ",
            "                ",
        };
    }

    PixelGrid SpriteAngel() {
        return {
            "    XXXXXXXX    ",
            "   X........X   ",
            "  X....XX....X  ",
            " X.....XX.....X ",
            " X....XXXX....X ",
            " X....XXXX....X ",
            " X....XXXX....X ",
            " X.....XX.....X ",
            " X.....XX.....X ",
            "  X....XX....X  ",
            "   X...XX...X   ",
            "    X..XX..X    ",
            "     X.XX.X     ",
            "      XXXX      ",
            "       XX       ",
            "                ",
        };
    }

    PixelGrid SpritePoop() {
        return {
            "  XXXX  ",
            " X....X ",
            " X.XX.X ",
            " X.XX.X ",
            " X....X ",
            "  XXXX  ",
            "   XX   ",
            "        ",
        };
    }

    // =============================================================================
    // LCD PALETTE
    // =============================================================================
    struct LCDPalette {
        sf::Color background;
        sf::Color foreground;
        sf::Color dark;
        sf::Color highlight;
        sf::Color alert;

        static LCDPalette ClassicGreen() {
            return {
                sf::Color(155, 188, 15),   // background
                sf::Color(15, 56, 15),     // foreground
                sf::Color(139, 172, 15),   // dark
                sf::Color(48, 98, 48),     // highlight
                sf::Color(200, 50, 50)     // alert
            };
        }
    };

    // =============================================================================
    // LIFE STAGES
    // =============================================================================
    enum class LifeStage { EGG, BABY, CHILD, TEEN, ADULT, SENIOR, DEAD };

    struct PetStats {
        int hunger = 4;
        int happiness = 4;
        int discipline = 0;
        int health = 4;
        int energy = 4;
        int age = 0;
        int weight = 5;
        int poopCount = 0;
        int careMistakes = 0;
        bool isSleeping = false;
        bool isSick = false;
        bool needsAttention = false;
        bool lightOn = true;
        LifeStage stage = LifeStage::EGG;
    };

    class Pet {
    public:
        Pet() : rng(std::random_device{}()) {}

        void Update(float dt) {
            timer += dt;
            animationTimer += dt;

            if (timer >= 30.0f) {
                timer = 0.0f;
                stats.age++;
                if (!stats.isSleeping && stats.stage != LifeStage::DEAD) {
                    DecayNeeds();
                    CheckEvolution();
                    CheckHealth();
                }
            }
        }

        void FeedMeal() {
            if (stats.isSleeping || stats.stage == LifeStage::DEAD) return;
            stats.hunger = std::min(4, stats.hunger + 2);
            stats.weight += 1;
            stats.happiness = std::min(4, stats.happiness + 1);
            if (stats.weight > 25) {
                stats.isSick = true;
                stats.health = std::max(0, stats.health - 1);
            }
        }

        void FeedSnack() {
            if (stats.isSleeping || stats.stage == LifeStage::DEAD) return;
            stats.happiness = std::min(4, stats.happiness + 1);
            stats.weight += 2;
            if (++snackCount > 5) {
                stats.isSick = true;
                stats.health = std::max(0, stats.health - 1);
            }
        }

        void ToggleLight() {
            stats.lightOn = !stats.lightOn;
            stats.isSleeping = !stats.lightOn;
            if (stats.isSleeping) stats.energy = 4;
        }

        void CleanPoop() {
            if (stats.poopCount > 0) {
                stats.poopCount = 0;
                stats.happiness = std::min(4, stats.happiness + 1);
            }
        }

        void GiveMedicine() {
            if (stats.stage == LifeStage::DEAD) return;
            stats.isSick = false;
            stats.health = std::min(4, stats.health + 2);
            snackCount = 0;
        }

        void PlayGame(bool won) {
            if (stats.isSleeping || stats.stage == LifeStage::DEAD) return;
            if (won) {
                stats.happiness = std::min(4, stats.happiness + 1);
                stats.weight = std::max(1, stats.weight - 1);
                stats.discipline = std::min(4, stats.discipline + 1);
            }
            else {
                stats.happiness = std::max(0, stats.happiness - 1);
            }
            stats.hunger = std::max(0, stats.hunger - 1);
        }

        void Discipline() {
            if (stats.needsAttention) {
                stats.discipline = std::min(4, stats.discipline + 1);
                stats.needsAttention = false;
                stats.happiness = std::max(0, stats.happiness - 1);
            }
            else {
                stats.careMistakes++;
                stats.happiness = std::max(0, stats.happiness - 1);
            }
        }

        void Revive() {
            stats = PetStats{};
            timer = 0.0f;
            animationTimer = 0.0f;
            snackCount = 0;
        }

        bool IsDead() const { return stats.stage == LifeStage::DEAD; }
        float GetAnimationTimer() const { return animationTimer; }
        const PetStats& GetStats() const { return stats; }

    private:
        void DecayNeeds() {
            if (stats.hunger > 0) stats.hunger--;
            if (stats.happiness > 0 && stats.poopCount == 0) stats.happiness--;
            if (stats.energy > 0 && !stats.isSleeping) stats.energy--;

            std::uniform_int_distribution<int> dist(1, 100);
            if (dist(rng) <= 15 && stats.poopCount < 4) {
                stats.poopCount++;
                if (stats.poopCount >= 2) {
                    stats.health = std::max(0, stats.health - 1);
                    if (stats.health <= 1) stats.isSick = true;
                }
            }
        }

        void CheckEvolution() {
            switch (stats.stage) {
            case LifeStage::EGG:    if (stats.age >= 1)  stats.stage = LifeStage::BABY; break;
            case LifeStage::BABY:   if (stats.age >= 3)  stats.stage = LifeStage::CHILD; break;
            case LifeStage::CHILD:  if (stats.age >= 6)  stats.stage = LifeStage::TEEN; break;
            case LifeStage::TEEN:   if (stats.age >= 10) stats.stage = LifeStage::ADULT; break;
            case LifeStage::ADULT:  if (stats.age >= 20) stats.stage = LifeStage::SENIOR; break;
            case LifeStage::SENIOR: if (stats.age >= 25 || stats.careMistakes >= 5) stats.stage = LifeStage::DEAD; break;
            default: break;
            }
        }

        void CheckHealth() {
            if (stats.hunger == 0 || stats.poopCount >= 2 || stats.weight > 30) {
                stats.health = std::max(0, stats.health - 1);
                if (stats.health <= 1) stats.isSick = true;
            }
            if (stats.health == 0) stats.stage = LifeStage::DEAD;
        }

        PetStats stats;
        int snackCount = 0;
        float timer = 0.0f;
        float animationTimer = 0.0f;
        std::mt19937 rng;
    };

    // =============================================================================
    // MINI GAME - Higher or Lower
    // =============================================================================
    class MiniGame {
    public:
        enum class State { IDLE, PLAYING, RESULT };

        void Start() {
            state = State::PLAYING;
            score = 0;
            tries = 0;
            currentNumber = Roll();
        }

        bool PlayTurn(bool playerThinksHigher) {
            if (state != State::PLAYING) return false;
            int newNumber = Roll();
            bool tamaHigher = newNumber > currentNumber;
            bool correct = (playerThinksHigher == tamaHigher);
            if (correct) score++;
            tries++;
            currentNumber = newNumber;
            if (tries >= 5) state = State::RESULT;
            return correct;
        }

        bool IsWon() const { return score >= 3; }
        State GetState() const { return state; }
        int GetScore() const { return score; }
        int GetCurrentNumber() const { return currentNumber; }
        void Reset() { state = State::IDLE; }

    private:
        int Roll() {
            std::uniform_int_distribution<int> dist(1, 9);
            return dist(rng);
        }

        State state = State::IDLE;
        int score = 0;
        int tries = 0;
        int currentNumber = 5;
        std::mt19937 rng{ std::random_device{}() };
    };

    // =============================================================================
    // RENDERER
    // =============================================================================
    class Renderer {
    public:
        void DrawSprite(sf::RenderWindow& window, const PixelGrid& grid, int scale,
            sf::Color fg, sf::Color bg, float x, float y) {
            sf::Texture& texture = TextureCache::Instance().Get(grid, scale, fg, bg);
            sf::Sprite sprite(texture);
            sprite.setPosition(Vec2(x, y));
            window.draw(sprite);
        }

        void DrawCat(sf::RenderWindow& window, Pet& pet, const LCDPalette& palette) {
            const PetStats& stats = pet.GetStats();
            float bounce = (stats.isSleeping || stats.stage == LifeStage::DEAD)
                ? 0.0f : sinf(pet.GetAnimationTimer() * 3.0f) * 5.0f;

            sf::Color color = stats.isSick ? sf::Color(150, 150, 150) : palette.foreground;

            if (stats.stage == LifeStage::EGG) {
                DrawSprite(window, SpriteEgg(), 5, palette.foreground, palette.background, 360, 200 + bounce);
            }
            else if (stats.stage == LifeStage::DEAD) {
                DrawSprite(window, SpriteSkull(), 6, sf::Color(150, 150, 150), palette.background, 360, 200 + bounce);
            }
            else if (stats.isSleeping) {
                DrawSprite(window, SpriteSleep(), 6, color, palette.background, 360, 200 + bounce);
            }
            else if (stats.isSick) {
                DrawSprite(window, SpriteSick(), 6, color, palette.background, 360, 200 + bounce);
            }
            else if (stats.stage == LifeStage::BABY) {
                DrawSprite(window, SpriteBaby(), 6, color, palette.background, 360, 200 + bounce);
            }
            else if (stats.stage == LifeStage::CHILD || stats.stage == LifeStage::TEEN) {
                DrawSprite(window, SpriteChild(), 6, color, palette.background, 360, 200 + bounce);
            }
            else {
                DrawSprite(window, SpriteAdult(), 6, color, palette.background, 360, 200 + bounce);
            }

            // Poop
            for (int i = 0; i < stats.poopCount; i++) {
                DrawSprite(window, SpritePoop(), 3, palette.foreground, palette.background, 100 + i * 50, 400);
            }
        }

        void DrawIcons(sf::RenderWindow& window, int selectedIcon, const LCDPalette& palette) {
            const char* labels[] = { "FEED", "LIGHT", "GAME", "MED", "CLEAN", "STATS", "DISC" };
            for (int i = 0; i < 7; i++) {
                bool isSelected = (i == selectedIcon);

                sf::RectangleShape box(sf::Vector2f(80, 50));
                box.setPosition(Vec2(40 + i * 105, 520));
                box.setFillColor(isSelected ? palette.highlight : palette.dark);
                box.setOutlineThickness(isSelected ? 3 : 1);
                box.setOutlineColor(isSelected ? palette.foreground : palette.dark);
                window.draw(box);

                sf::Text text(FontManager::Get(), labels[i], 10);
                text.setPosition(Vec2(45 + i * 105, 552));
                text.setFillColor(palette.foreground);
                window.draw(text);
            }
        }

        void DrawStatusScreen(sf::RenderWindow& window, const PetStats& stats, const LCDPalette& palette) {
            sf::RectangleShape background(sf::Vector2f(420, 380));
            background.setPosition(Vec2(190, 80));
            background.setFillColor(palette.dark);
            background.setOutlineThickness(4);
            background.setOutlineColor(palette.foreground);
            window.draw(background);

            DrawMeter(window, "HUNGRY:", stats.hunger, 4, 220, 110, palette.alert);
            DrawMeter(window, "HAPPY:", stats.happiness, 4, 220, 150, palette.highlight);
            DrawMeter(window, "DISC:", stats.discipline, 4, 220, 190, palette.foreground);
            DrawMeter(window, "HEALTH:", stats.health, 4, 220, 230, sf::Color(50, 200, 50));
            DrawMeter(window, "ENERGY:", stats.energy, 4, 220, 270, sf::Color(50, 150, 200));

            sf::Text ageText(FontManager::Get(),
                ("AGE:" + std::to_string(stats.age) + " WT:" + std::to_string(stats.weight) + "g").c_str(), 14);
            ageText.setPosition(Vec2(220, 310));
            ageText.setFillColor(palette.foreground);
            window.draw(ageText);

            sf::Text mistakeText(FontManager::Get(),
                ("MISTAKES:" + std::to_string(stats.careMistakes)).c_str(), 12);
            mistakeText.setPosition(Vec2(220, 340));
            mistakeText.setFillColor(palette.alert);
            window.draw(mistakeText);

            if (stats.isSick) {
                sf::Text sickText(FontManager::Get(), "SICK!", 16);
                sickText.setPosition(Vec2(220, 370));
                sickText.setFillColor(palette.alert);
                window.draw(sickText);
            }
        }

        void DrawMiniGame(sf::RenderWindow& window, MiniGame& game, const LCDPalette& palette) {
            window.clear(palette.dark);

            sf::Text title(FontManager::Get(), "HIGHER OR LOWER?", 28);
            title.setPosition(Vec2(220, 50));
            title.setFillColor(palette.foreground);
            window.draw(title);

            sf::Text numberText(FontManager::Get(),
                ("NUMBER: " + std::to_string(game.GetCurrentNumber())).c_str(), 36);
            numberText.setPosition(Vec2(340, 180));
            numberText.setFillColor(palette.highlight);
            window.draw(numberText);

            sf::Text instruction(FontManager::Get(), "A: Mine Higher  B: Tama Higher", 20);
            instruction.setPosition(Vec2(220, 320));
            instruction.setFillColor(palette.foreground);
            window.draw(instruction);

            sf::Text scoreText(FontManager::Get(),
                ("SCORE: " + std::to_string(game.GetScore()) + "/5").c_str(), 24);
            scoreText.setPosition(Vec2(340, 420));
            scoreText.setFillColor(palette.highlight);
            window.draw(scoreText);
        }

        void DrawGameOver(sf::RenderWindow& window, bool won, const LCDPalette& palette) {
            sf::RectangleShape overlay(sf::Vector2f(800, 600));
            overlay.setFillColor(sf::Color(0, 0, 0, 200));
            window.draw(overlay);

            sf::Text result(FontManager::Get(), won ? "YOU WON!" : "YOU LOST!", 40);
            result.setPosition(Vec2(300, 250));
            result.setFillColor(won ? palette.highlight : palette.alert);
            window.draw(result);

            sf::Text continueText(FontManager::Get(), "ENTER: Continue", 20);
            continueText.setPosition(Vec2(320, 350));
            continueText.setFillColor(palette.foreground);
            window.draw(continueText);
        }

        void DrawSleepOverlay(sf::RenderWindow& window) {
            sf::RectangleShape overlay(sf::Vector2f(800, 600));
            overlay.setFillColor(sf::Color(0, 0, 60, 150));
            window.draw(overlay);
        }

        void DrawDeathScreen(sf::RenderWindow& window, const PetStats& stats, const LCDPalette& palette) {
            sf::RectangleShape overlay(sf::Vector2f(800, 600));
            overlay.setFillColor(sf::Color(0, 0, 0, 220));
            window.draw(overlay);

            sf::Text rip(FontManager::Get(), "R.I.P.", 48);
            rip.setPosition(Vec2(340, 180));
            rip.setFillColor(sf::Color(150, 150, 150));
            window.draw(rip);

            sf::Text ageText(FontManager::Get(),
                ("LIFESPAN: " + std::to_string(stats.age) + " DAYS").c_str(), 18);
            ageText.setPosition(Vec2(260, 260));
            ageText.setFillColor(sf::Color::White);
            window.draw(ageText);

            sf::Text restartText(FontManager::Get(), "A+C: Restart", 16);
            restartText.setPosition(Vec2(280, 320));
            restartText.setFillColor(sf::Color::Yellow);
            window.draw(restartText);
        }

        void DrawAttentionIcon(sf::RenderWindow& window, const LCDPalette& palette) {
            sf::CircleShape alert(20);
            alert.setPosition(Vec2(720, 30));
            alert.setFillColor(palette.alert);
            window.draw(alert);

            sf::Text exclamation(FontManager::Get(), "!", 28);
            exclamation.setPosition(Vec2(728, 28));
            exclamation.setFillColor(sf::Color::White);
            window.draw(exclamation);
        }

        void DrawCRTScanlines(sf::RenderWindow& window) {
            sf::RectangleShape scanline(sf::Vector2f(800, 2));
            scanline.setFillColor(sf::Color(0, 0, 0, 40));
            for (int y = 0; y < 600; y += 4) {
                scanline.setPosition(Vec2(0, (float)y));
                window.draw(scanline);
            }
        }

    private:
        void DrawMeter(sf::RenderWindow& window, const char* label, int value, int max,
            float x, float y, sf::Color color) {
            sf::Text text(FontManager::Get(), label, 14);
            text.setPosition(Vec2(x, y));
            text.setFillColor(sf::Color::White);
            window.draw(text);

            for (int i = 0; i < max; i++) {
                sf::RectangleShape bar(sf::Vector2f(20, 15));
                bar.setPosition(Vec2(x + 80 + i * 35, y));
                bar.setFillColor(i < value ? color : sf::Color(80, 80, 80));
                window.draw(bar);
            }
        }
    };

    // =============================================================================
    // MAIN GAME
    // =============================================================================
    class Game {
    public:
        Game()
            : window(sf::VideoMode(sf::Vector2u(800, 600)), "VirtualCat - SFML 3.1", sf::Style::Close),
            selectedIcon(0),
            showStatus(false),
            inMiniGame(false),
            showGameOver(false),
            palette(LCDPalette::ClassicGreen()) {
            window.setFramerateLimit(60);
            pet = std::make_unique<Pet>();
        }

        void Run() {
            sf::Clock clock;
            while (window.isOpen()) {
                float dt = clock.restart().asSeconds();
                ProcessEvents();
                if (pet && !inMiniGame && !showGameOver) {
                    pet->Update(dt);
                }
                Render();
            }
        }

    private:
        void ProcessEvents() {
            while (const auto event = window.pollEvent()) {
                if (event->is<sf::Event::Closed>()) {
                    window.close();
                    return;
                }
                if (const auto* keyEvent = event->getIf<sf::Event::KeyPressed>()) {
                    HandleKeyPress(keyEvent->code);
                }
            }
        }

        void HandleKeyPress(sf::Keyboard::Key key) {
            if (key == sf::Keyboard::Key::P) {
                CyclePalette();
                return;
            }

            if (pet && pet->IsDead()) {
                if (key == sf::Keyboard::Key::A || key == sf::Keyboard::Key::C) {
                    pet->Revive();
                }
                return;
            }

            if (showGameOver) {
                if (key == sf::Keyboard::Key::Enter) {
                    showGameOver = false;
                    miniGame.Reset();
                }
                return;
            }

            if (inMiniGame) {
                if (miniGame.GetState() == MiniGame::State::PLAYING) {
                    if (key == sf::Keyboard::Key::A) {
                        miniGame.PlayTurn(true);
                        CheckMiniGameEnd();
                    }
                    else if (key == sf::Keyboard::Key::B) {
                        miniGame.PlayTurn(false);
                        CheckMiniGameEnd();
                    }
                }
                return;
            }

            switch (key) {
            case sf::Keyboard::Key::Left:
                selectedIcon = (selectedIcon + 6) % 7;
                break;
            case sf::Keyboard::Key::Right:
                selectedIcon = (selectedIcon + 1) % 7;
                break;
            case sf::Keyboard::Key::Enter:
            case sf::Keyboard::Key::Space:
                ActivateIcon();
                break;
            case sf::Keyboard::Key::S:
                showStatus = !showStatus;
                break;
            case sf::Keyboard::Key::Escape:
                window.close();
                break;
            default:
                break;
            }
        }

        void ActivateIcon() {
            if (!pet || pet->IsDead()) return;
            switch (selectedIcon) {
            case 0: pet->FeedMeal(); break;
            case 1: pet->ToggleLight(); break;
            case 2:
                if (!pet->GetStats().isSleeping) {
                    inMiniGame = true;
                    miniGame.Start();
                }
                break;
            case 3: pet->GiveMedicine(); break;
            case 4: pet->CleanPoop(); break;
            case 5: showStatus = !showStatus; break;
            case 6: pet->Discipline(); break;
            }
        }

        void CheckMiniGameEnd() {
            if (miniGame.GetState() == MiniGame::State::RESULT) {
                pet->PlayGame(miniGame.IsWon());
                showGameOver = true;
                inMiniGame = false;
            }
        }

        void CyclePalette() {
            static int index = 0;
            LCDPalette palettes[] = { LCDPalette::ClassicGreen() };
            palette = palettes[index++ % 1];
        }

        void Render() {
            window.clear(palette.background);

            if (pet) {
                renderer.DrawCat(window, *pet, palette);
                renderer.DrawIcons(window, selectedIcon, palette);
                if (showStatus) renderer.DrawStatusScreen(window, pet->GetStats(), palette);
                if (pet->GetStats().isSleeping) renderer.DrawSleepOverlay(window);
                if (pet->IsDead()) renderer.DrawDeathScreen(window, pet->GetStats(), palette);
                if (pet->GetStats().needsAttention && fmodf(pet->GetAnimationTimer(), 1.0f) < 0.5f) {
                    renderer.DrawAttentionIcon(window, palette);
                }
            }

            if (inMiniGame) {
                renderer.DrawMiniGame(window, miniGame, palette);
            }
            else if (showGameOver) {
                renderer.DrawGameOver(window, miniGame.IsWon(), palette);
            }

            sf::Text info(FontManager::Get(), "ARROWS:Icon ENTER:Select S:Stats P:Palette A/B:Game", 12);
            info.setPosition(Vec2(10, 10));
            info.setFillColor(palette.foreground);
            window.draw(info);

            renderer.DrawCRTScanlines(window);
            window.display();
        }

        sf::RenderWindow window;
        std::unique_ptr<Pet> pet;
        MiniGame miniGame;
        Renderer renderer;
        int selectedIcon;
        bool showStatus;
        bool inMiniGame;
        bool showGameOver;
        LCDPalette palette;
    };

} // namespace VirtualCat

// =============================================================================
// ENTRY POINT
// =============================================================================
int main() {
    try {
        VirtualCat::Game game;
        game.Run();
    }
    catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << std::endl;
        return -1;
    }
    return 0;
}
