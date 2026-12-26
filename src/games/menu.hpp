#pragma once

#include <Arduino.h>
#include <array>

#include "basegame.hpp"
#include "display.hpp"


#define BG_COLOR 0, 0, 0
#define FG_COLOR 255, 255, 255


namespace menu
{
    class Menu
    {
        protected:
            matrix::Matrix &m;
            const std::array<base::BaseGame *, 2> &g;
            uint8_t current_page = 0;

            int selected_item = 0;

        public:
            Menu(
                matrix::Matrix &mat,
                std::array<base::BaseGame *, 2> &games
            );

            void setPage(int page);
            void nextPage();
            void prevPage();
            uint8_t getPage();

            bool settingsPage(uint8_t button_presses);

            void update_page();
            void reset();

            base::BaseGame &getGame();
    };
}
