#include "display.hpp"
#include "menu.hpp"


using namespace menu;


Menu::Menu(
    matrix::Matrix &mat, 
    std::array<base::BaseGame *, 2> &games
)
 : m(mat), g(games)
{}


void Menu::setPage(int page)
{
    // do nothing if OOR
    if (0 > page || page >= g.size())
        return;

    // set page and upsate
    current_page = page;
    update_page();
}


void Menu::nextPage()
{
    setPage(current_page + 1);
}
void Menu::prevPage()
{
    setPage(current_page - 1);
}


uint8_t Menu::getPage()
{
    return current_page;
}


void Menu::update_page()
{
    // clear screen
    m.fillRect(0, 10, 64, 22, matrix::rgb(BG_COLOR));

    // print current game
    m.display->setCursor(17, 20);
    m.display->setTextColor(matrix::rgb(FG_COLOR));

    m.display->printf(g[current_page]->getName());

    // left arrow
    if (current_page > 0)
    {
        m.display->fillTriangle(
            5, 13,
            0, 16,
            5, 19,
            matrix::rgb(FG_COLOR)
        );
    }

    // right arrow
    if (current_page < g.size() -1)
    {
        m.display->fillTriangle(
            59, 13,
            64, 16,
            59, 19,
            matrix::rgb(FG_COLOR)
        );
    }
}


void Menu::reset()
{
    // clear screen
    m.fillRect(0, 0, 64, 32, matrix::rgb(BG_COLOR));

    // write "Menu"
    m.display->setCursor(22, 3);
    m.display->setTextColor(matrix::rgb(FG_COLOR));

    m.display->print("Menu");

    update_page();
}


base::BaseGame &Menu::getGame()
{
    return *g[current_page];
}