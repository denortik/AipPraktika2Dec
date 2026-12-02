#include <cstddef>
#include <cassert>
#include <stdexcept>

namespace topit {
    struct p_t {
        int x, y;
    };
    bool operator==(p_t a, p_t b);
    bool operator!=(p_t a, p_t b);

    struct IDraw {
        virtual p_t begin() const = 0;
        virtual p_t next(p_t curr) const = 0;
        virtual ~IDraw() = default;
    };

    template< class T >
    T* extend(const T* a, size_t sz, size_t d) {
        T* r = new T[sz + d];
        for (size_t i = 0; i < sz; ++i) {
            try {
                r[i] = a[i];
            }
            catch (...) {
                delete[] r;
                throw;
            }
        }
        return r;
    }

    void points(const IDraw& shp, p_t** pts, size_t& sz);

    struct Pt : IDraw {
        explicit Pt(p_t t);
        p_t begin() const override;
        p_t next(p_t) const override;
    private:
        p_t a;
    };

    struct Rect : IDraw {
        Rect(p_t ll, int w, int h);
        p_t begin() const override;
        p_t next(p_t curr) const override;
    private:
        p_t ll_, ur_;
    };
}

int main() {
    using topit::p_t;
    using topit::IDraw;

    {
        IDraw* shp = new topit::Pt(p_t{ 1, 2 });
        p_t* dots = nullptr;
        size_t sz = 0;
        try {
            topit::points(*shp, &dots, sz);
        }
        catch (...) {
            delete shp;
            return 1;
        }
        assert(sz == 1 && "bad points extraction");
        assert((dots[0] == p_t{ 1, 2 }) && "bad point inside");
        delete[] dots;
        delete shp;
    }

    {
        IDraw* shp = nullptr;
        p_t* dots = nullptr;
        size_t sz = 0;
        try {
            shp = new topit::Rect(p_t{ 0, 0 }, 3, 2);
            topit::points(*shp, &dots, sz);
        }
        catch (...) {
            delete shp;
            return 1;
        }
        assert(sz == 10 && "bad rect points count");
        assert((dots[0] == p_t{ 0, 0 }) && "bad first rect point");
        assert((dots[1] == p_t{ 1, 0 }) && "bad second rect point");
        delete[] dots;
        delete shp;
    }
}

bool topit::operator==(p_t a, p_t b) {
    return a.x == b.x && a.y == b.y;
}
bool topit::operator!=(p_t a, p_t b) {
    return !(a == b);
}

void topit::points(const IDraw& shp, p_t** pts, size_t& sz) {
    p_t first = shp.begin();
    size_t cap_res = 1, sz_res = 0;
    p_t* res = new p_t[cap_res];
    p_t curr = first;
    do {
        if (sz_res == cap_res) {
            try {
                p_t* tmp = extend(res, sz_res, sz_res);
                delete[] res;
                res = tmp;
                cap_res *= 2;
            }
            catch (...) {
                delete[] res;
                throw;
            }
        }
        res[sz_res++] = curr;
        curr = shp.next(curr);
    } while (curr != first);
    sz = sz_res;
    *pts = res;
}

topit::Pt::Pt(p_t t) :
    a{ t }
{
}
topit::p_t topit::Pt::begin() const {
    return a;
}
topit::p_t topit::Pt::next(p_t) const {
    return a;
}

topit::Rect::Rect(p_t ll, int w, int h) :
    ll_{ ll },
    ur_{ ll.x + w, ll.y + h }
{
    if (w <= 0 || h <= 0) {
        throw std::invalid_argument("bad rect size");
    }
}
topit::p_t topit::Rect::begin() const {
    return ll_;
}
topit::p_t topit::Rect::next(p_t c) const {
    if (c.y == ll_.y && c.x < ur_.x) {
        return { c.x + 1, c.y };
    }
    else if (c.x == ur_.x && c.y < ur_.y) {
        return { c.x, c.y + 1 };
    }
    else if (c.y == ur_.y && c.x > ll_.x) {
        return { c.x - 1, c.y };
    }
    else if (c.x == ll_.x && c.y > ll_.y) {
        return { c.x, c.y - 1 };
    }
    return ll_;
}