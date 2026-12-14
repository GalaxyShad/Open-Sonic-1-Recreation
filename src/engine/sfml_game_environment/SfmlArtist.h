#ifndef OS1R_SFMLARTIST_H
#define OS1R_SFMLARTIST_H

#include "SFML/Graphics/Color.hpp"
#include "engine/core/game_enviroment/artist/Artist.h"

#include "SFML/Graphics.hpp"
#include "engine/core/game_enviroment/artist/color.hpp"
#include "engine/core/game_enviroment/artist/sprite.hpp"
#include <functional>
#include <optional>

struct SfmlTexture : public art::Texture {
    explicit SfmlTexture(const sf::Texture &tex) : internal(tex) {}
    sf::Texture internal;
};

class SfmlArtist : public art::Artist {
public:
    explicit SfmlArtist(sf::RenderWindow &renderWindow);

    void setBackgroundColor(art::Color color) override {
        bgColor_ = sf::Color(color.rgba());
    }

    void drawTextureRect(const art::Texture &texture,
                         art::Rect rect, art::Vector2D<float> pos,
                         art::Artist::TransformProps transform = {
                             .scale = {.x = 1.f, .y = 1.f}}) override;

    void drawSprite(const art::Sprite &sprite,
                    art::Vector2D<float> pos,
                    art::Artist::TransformProps transform = {
                        .scale = {.x = 1.f, .y = 1.f}}) override;

    void drawText(const std::string &text, art::Vector2D<float> pos,
                  const art::SpriteFont &font, DrawTextProps props = {}) override;

    void drawRectangleRadius(art::Vector2D<float> radius,
                             art::Vector2D<float> pos,
                             DrawRectangleProps props = {}) override;

    void renderClear();
    void render();

    inline sf::RenderWindow &sfmlRenderWindow() { return renderWindow_; }

private:
    sf::RenderWindow &renderWindow_;
    sf::Color bgColor_;

private:
    std::string::const_iterator procTextRowAndReturnWidth(
        std::string::const_iterator startString,
        std::string::const_iterator endString,
        const art::SpriteFont &font,
        std::function<void(char letter,
                           std::optional<art::Sprite> letterSpr,
                           const art::Vector2D<float> &pos)>
            onLetter);
};

#endif // OS1R_SFMLARTIST_H
