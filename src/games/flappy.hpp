#include "controller.hpp"
#include "basegame.hpp"
#include "display.hpp"
#include "panel_config.h"


#define GRAVITY 0.15
#define WORLD_ACC .2
#define WORLD_START_VEL 10
#define WALL_DISTANCE 20
#define WALL_THICKNESS 4
#define WALL_GAP_HEIGHT 12
#define MIN_WALL_HEIGHT 2
#define MAX_WALL_HEIGHT ((PANEL_HEIGHT - MIN_WALL_HEIGHT) - WALL_GAP_HEIGHT)
#define FIRST_WALL 40

#define JUMP_SPEED -.04

#define BIRD_X 10
#define BIRD_SIZE 2


#define BG_COLOR 0, 0, 0
#define WALL_COLOR 0, 130, 10
#define BIRD_COLOR 255, 255, 0
#define BIRD_BEAK_COLOR 247, 87, 12
#define BIRD_PUPIL_COLOR 32, 32, 105
#define TEXT_COLOR 255, 0, 0


namespace flappy
{
    class Flappy : public base::BaseGame
    {
        protected:
            float start_speed = WORLD_START_VEL;
            float acc = WORLD_ACC;

            matrix::Matrix &m;
            controller::Controller &control;

            double bird_y = BIRD_SIZE;
            double bird_vel_y = 0;

            double world_pos = 0;
            double world_vel = WORLD_START_VEL;

            int wall_heights[32] = {0};  // hard coded max walls, may cause problems
            int first_wall_position = FIRST_WALL;

            bool score_counted_for_wall = false;

            uint highscore = 0;
            uint score = 0;
            uint last_score = 0;

            uint random_wall_height();
            void init_walls();

        public:
            static const char *name;

            Flappy(matrix::Matrix &mat, controller::Controller &controller);

            bool step(double delta) override;
            void render() override;
            void game_over_screen() override;
            void reset() override;

            const char *getName() override;
            void drawTitle() override;

            std::vector<std::pair<const char*, std::pair<double, double>>> getSettings() override;
            void setSetting(uint setting_id, double value) override;
    };
}
