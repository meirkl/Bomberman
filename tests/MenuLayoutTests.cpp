#include "app/MenuLayout.h"
#include "app/LevelSelect.h"
#include <cassert>
#include <cmath>

int main() {
    assert(MenuLayout::rows == arcade::Back);
    for (int i = 0; i < LevelGrid::capacity; ++i) {
        auto r = LevelGrid::card(i);
        assert(r.left >= 0 && r.left + r.width <= 1600 && r.top > 100 && r.top + r.height < 950);
        assert(LevelGrid::hit({r.left + 20, r.top + 20}, 10) == i);
        assert(LevelGrid::hit({r.left + r.width + 4, r.top + 20}, 10) == -1);
    }
    assert(LevelGrid::hit({400, 200}, 1) == -1);
    for (auto [w, h] :
         {std::pair{1024, 768}, {1280, 800}, {1440, 900}, {1920, 1080}, {3440, 1440}, {5120, 1440}}) {
        MenuLayout l(w, h);
        assert(l.streakEnd() > 840);
        assert(l.streakEnd() + 480 < l.width);
        assert(l.scale * 1000 <= h + .001f);
        for (int i = 0; i < MenuLayout::rows; i++) {
            auto r = l.row(i);
            assert(r.left >= 0 && r.left + r.width <= l.width);
            assert(l.hit({l.column, r.top + 40}) == i);
            assert(l.hit({l.column, r.top + r.height + 8}) == -1);
            if (i + 1 < MenuLayout::rows)
                assert(r.top + r.height + 5 < l.row(i + 1).top);
        }
        assert(l.hit({10, 10}) == -1);
        assert(l.row(5).top + l.row(5).height < 829);
    }
}
