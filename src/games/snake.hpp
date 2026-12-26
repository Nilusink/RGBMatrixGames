#include <cmath>

#include "panel_config.h"
#include "controller.hpp"
#include "basegame.hpp"
#include "display.hpp"


#define STEP_TIME 0.2


#define BG_COLOR 0, 0, 0
#define SNAKE_BODY_COLOR 0, 0, 255
#define SNAKE_HEAD_COLOR 0, 255, 0
#define APPLE_COLOR 255, 0, 0
#define SNAKE_SIZE_MULTIPLIER 4

#define GAME_SIZE_X PANEL_WIDTH / SNAKE_SIZE_MULTIPLIER
#define GAME_SIZE_Y PANEL_HEIGHT / SNAKE_SIZE_MULTIPLIER


namespace snake
{
    class Snake : public base::BaseGame
    {
        private:
            double step_time = STEP_TIME;
            bool loop_walls = false;

            matrix::Matrix &m;
            controller::Controller &control;
            base::point_t positions[GAME_SIZE_X * GAME_SIZE_Y];
            base::point_t apple_pos;
            uint8_t facing = 0;
            uint size = 0;

            float time_since_step = 0;

            void reset_snake();
            void generate_apple();

        public:
            static const char *name;

            Snake(matrix::Matrix &mat, controller::Controller &controller);

            bool step(double delta) override;
            void render() override;
            void game_over_screen() override;
            void reset() override;

            const char *getName() override;
            void drawTitle() override;

            std::vector<std::pair<const char*, std::array<double, 4>>> getSettings() override;
            void setSetting(uint setting_id, double value) override;
    };
}
