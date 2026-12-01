#include "Figure.h"


Figure::Figure(LatticeCoord pivot): pivot(pivot)
{
    // TODO: check validity of coords

}

Figure::Figure(int a, int b, int c): pivot{a, b, c}
{
    // TODO: check validity of coords
}

void Figure::rotateAround(int nTimes60Grad) {
    for (auto& triangle : triangles) {
        triangle.rotateAround(this->pivot, nTimes60Grad);
    }
}


Figure1::Figure1(int a, int b, int c): Figure(a, b, c)
{
    pivot = LatticeCoord{a, b, c};
    // (1,0,1), (1,0,0), (2,0,0)
    // TODO: why is it rotated?
    triangles.emplace_back(a + 1, b, c + 1);
    triangles.emplace_back(a + 1, b, c);
    triangles.emplace_back(a + 2, b, c);
}

Figure1::Figure1(LatticeCoord pivot): Figure1(pivot.a, pivot.b, pivot.c)
{
// TODO TBI
}
