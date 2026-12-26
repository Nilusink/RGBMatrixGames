#include <Arduino.h>

#include "flappy.hpp"


using namespace flappy;


Flappy::Flappy(matrix::Matrix &mat, controller::Controller &controller)
 : m(mat), control(controller)
{
    // generate walls
    init_walls();
}


void Flappy::init_walls()
{
    for (uint n_wall = 0; n_wall < PANEL_WIDTH / WALL_DISTANCE; n_wall++)
    {
        wall_heights[n_wall] = random_wall_height();
    }
}


uint Flappy::random_wall_height()
{
    // dynamicall generate walls
    int last_wall_height = wall_heights[(int)floor(PANEL_WIDTH / WALL_DISTANCE) - 1];
    double max_deviation = 2 + MAX_WALL_HEIGHT * (10 / world_vel);

    return random(
        max(2, (int)floor(last_wall_height - max_deviation)),
        min(MAX_WALL_HEIGHT, (int)(ceil(last_wall_height + max_deviation)))
    );
}


bool Flappy::step(double delta)
{
    // walls
    // check if first wall is out of screen
    if (first_wall_position - floor(world_pos) <= -WALL_THICKNESS)
    {   // need new walls
        score_counted_for_wall = false;

        first_wall_position += WALL_DISTANCE;

        // re-assign wall-heights list
        uint n_wall = 0;
        for (; n_wall < PANEL_WIDTH / WALL_DISTANCE; n_wall++)
        {
            wall_heights[n_wall] = wall_heights[n_wall + 1];
        }

        // generate new wall at end
        wall_heights[n_wall] = random_wall_height();
    }

    // physics
    bird_vel_y += GRAVITY * delta;

    // center press is stop
    if (control.getButtons() & JOY_DEPRESS)
        return false;

    if ((control.getButtons() & JOY_ARROWS) && bird_vel_y > JUMP_SPEED / 5)
    {
        bird_vel_y = JUMP_SPEED;
    }

    bird_y += bird_vel_y;

    world_vel += acc * delta;
    world_pos += world_vel * delta;


    // check for collisions
    /// floor
    if (bird_y >= PANEL_HEIGHT)
    {
        return false;
    }

    /// walls
    //// check x then y 
    if
    (
        (world_pos + BIRD_X) - BIRD_SIZE <= first_wall_position + WALL_THICKNESS
        && (world_pos + BIRD_X) + BIRD_SIZE >= first_wall_position
    )
    {
        if
        (
            bird_y + BIRD_SIZE >= wall_heights[0] + WALL_GAP_HEIGHT
            || bird_y - BIRD_SIZE <= wall_heights[0]
        )
        {
            return false;
        }
    }

    // only count up once per wall :-)
    if ((world_pos + BIRD_X) - BIRD_SIZE >= first_wall_position && !score_counted_for_wall)
    {
        score_counted_for_wall = true;
        score++;
    }

    return true;
}


void Flappy::render()
{
    // walls
    float disp_pos;
    for (uint n_wall = 0; n_wall < PANEL_WIDTH / WALL_DISTANCE; n_wall++)
    {
        disp_pos = (first_wall_position - world_pos) + WALL_DISTANCE * n_wall;

        // only draw walls that are on screen
        if (disp_pos >= -WALL_THICKNESS && disp_pos <= PANEL_WIDTH)
        {
            // m.fillCircle(disp_pos, wall_heights[n_wall], 2, matrix::rgb(WALL_COLOR));
            // upper wall
            m.fillAntiAliaseRect(
                disp_pos,
                0,
                WALL_THICKNESS,
                wall_heights[n_wall],
                {WALL_COLOR}
            );

            // lower wall
            m.fillAntiAliaseRect(
                disp_pos,
                wall_heights[n_wall] + WALL_GAP_HEIGHT,
                WALL_THICKNESS,
                PANEL_HEIGHT - (wall_heights[n_wall] + WALL_GAP_HEIGHT),
                {WALL_COLOR}
            );

            // clear area to next wall
            // upper wall
            m.fillRect(
                disp_pos + WALL_THICKNESS + 1,
                0,
                2,
                wall_heights[n_wall] + 1,
                matrix::rgb(BG_COLOR)
            );

            // lower wall
            m.fillRect(
                disp_pos + WALL_THICKNESS + 1,
                wall_heights[n_wall] + WALL_GAP_HEIGHT,
                2,
                PANEL_HEIGHT - (wall_heights[n_wall] + WALL_GAP_HEIGHT),
                matrix::rgb(BG_COLOR)
            );
        }
    }


    // bird
    m.fillRect(
        BIRD_X - BIRD_SIZE,
        bird_y - BIRD_SIZE - 2,
        BIRD_SIZE * 2,
        2,
        matrix::rgb(BG_COLOR)
    );

    m.fillRect(
        BIRD_X - BIRD_SIZE,
        bird_y + BIRD_SIZE,
        BIRD_SIZE * 2,
        2,
        matrix::rgb(BG_COLOR)
    );

    m.fillAntiAliaseRect(
        BIRD_X - BIRD_SIZE,
        bird_y - BIRD_SIZE,
        BIRD_SIZE * 2,
        BIRD_SIZE * 2,
        {BIRD_COLOR}
    );

    // eyes
    if (bird_vel_y >= 0)
    {
        // down
        m.fillRect(
            BIRD_X,
            bird_y,
            2,
            2,
            matrix::rgb(255, 255, 255)
        );
        m.display->drawPixel(
            BIRD_X,
            bird_y + 1,
            matrix::rgb(BIRD_PUPIL_COLOR)
        );
        // m.display->drawLine(
        //     BIRD_X-1, bird_y,
        //     BIRD_X-1, bird_y+1,
        //     matrix::rgb(BIRD_BEAK_COLOR)
        // );
    }

    if (bird_vel_y <= 0)
    {
        // up
        m.fillRect(
            BIRD_X,
            bird_y-2,
            2,
            2,
            matrix::rgb(255, 255, 255)
        );
        m.display->drawPixel(
            BIRD_X + 1,
            bird_y - 1,
            matrix::rgb(BIRD_PUPIL_COLOR)
        );
    }

    /// clear previous number
    m.fillRect(
        (score > 9) ? ((score > 99) ? 46 : 52) : 58,
        0,
        17,
        16,
        matrix::rgb(BG_COLOR)
    );

    m.display->setCursor(((score > 9) ? ((score > 99) ? 46 : 52) : 58), 1);
    m.display->setTextColor(matrix::rgb(TEXT_COLOR));
    m.display->printf("%d", score);

    last_score = score;
}


void Flappy::game_over_screen()
{
    m.fillRect(
        (highscore > 9) ? ((highscore > 99) ? 45 : 51) : 57,
        0,
        17,
        16,
        matrix::rgb(BG_COLOR)
    );

    m.display->setCursor(((score > 9) ? ((score > 99) ? 46 : 52) : 58), 1);
    m.display->setTextColor(matrix::rgb(TEXT_COLOR));

    m.display->printf("%d", score);
    highscore = max(highscore, score);

    m.display->setCursor(((highscore > 9) ? ((highscore > 99) ? 46 : 52) : 58), 9);
    m.display->setTextColor(matrix::rgb(TEXT_COLOR));
    m.display->printf("%d", highscore);
}


void Flappy::reset()
{
    m.clear({BG_COLOR});

    // reset game variables
    bird_y = BIRD_SIZE;
    bird_vel_y = 0;

    world_pos = 0;
    world_vel = start_speed;
    first_wall_position = FIRST_WALL;

    score_counted_for_wall = false;

    score = 0;

    // re-generate walls
    init_walls();
}


const char *Flappy::getName()
{
    return "Flappy Bird";
}


void Flappy::drawTitle()
{
    m.display->setCursor(14, 7);
    m.display->print("Flappy");

    m.display->setCursor(17, 16);
    m.display->print("Bird");
}


std::vector<std::pair<const char*, std::array<double, 4>>> Flappy::getSettings()
{
    return {
        {"vel", {start_speed, .1, 1, 100}},
        {"acc", {acc, .05, 0.05, 1}}
    };
}


void Flappy::setSetting(uint settings_id, double value)
{
    switch (settings_id)
    {
        case 0:
            start_speed = value;
            break;
        
        case 1:
            acc = value;
            break;
    }
}