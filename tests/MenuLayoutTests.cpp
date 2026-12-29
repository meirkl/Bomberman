#include "app/MenuLayout.h"
#include <cassert>
#include <cmath>

int main() {
    for (auto [w, h] :
         {std::pair{1024, 768}, {1280, 800}, {1440, 900}, {1920, 1080}, {3440, 1440}, {5120, 1440}}) {
        MenuLayout l(w, h);
        assert(l.streakEnd() > 840);
        assert(l.streakEnd() + 480 < l.width);
        assert(l.scale * 1000 <= h + .001f);
        for (int i = 0; i < 4; i++) {
            auto r = l.row(i);
            assert(r.left >= 0 && r.left + r.width <= l.width);
            assert(l.hit({l.column, r.top + 40}) == i);
            assert(l.hit({l.column, r.top + r.height + 8}) == -1);
            if (i < 3)
                assert(r.top + r.height + 5 < l.row(i + 1).top);
        }
        assert(l.hit({10, 10}) == -1);
        assert(l.row(3).top + l.row(3).height < 829);
    }
}
