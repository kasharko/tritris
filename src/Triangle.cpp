#include "Triangle.h"
#include <stdexcept>

Triangle::Triangle(int a, int b, int c, bool filled)
    : a(a), b(b), c(c), filled(filled) {
  if (a + b + c != 1 && a + b + c != 2)
    throw std::invalid_argument(
        "Invalid triangle coordinates: a + b + c must equal 1 or 2.");
}

Triangle::~Triangle() = default;

Point2 Triangle::getCenter() const { return toCartesian(latticeCoord()); }

LatticeCoord Triangle::getLeftVertex() const {
  LatticeCoord shift;
  if (this->isUp())
    shift = {-1, -1, 0};
  else
    shift = {-1, 0, 0};
  return this->latticeCoord() + shift;
}

LatticeCoord Triangle::getRightVertex() const {
  LatticeCoord shift;
  if (this->isUp())
    shift = {0, -1, -1};
  else
    shift = {0, 0, -1};
  return this->latticeCoord() + shift;
}

LatticeCoord Triangle::getVerticalVertex() const {
  LatticeCoord shift;
  if (this->isUp())
    shift = {-1, 0, -1};
  else
    shift = {0, -1, 0};
  return this->latticeCoord() + shift;
}

void Triangle::rotateAroundZero(int nTimes60Deg) {
  nTimes60Deg = (6 + nTimes60Deg % 6) % 6;
  switch (nTimes60Deg) {
  case 0:
    break;
  case 1:
    moveTo(1 - b, 1 - c, 1 - a);
    break;
  case 2:
    moveTo(c, a, b);
    break;
  case 3:
    moveTo(1 - a, 1 - b, 1 - c);
    break;
  case 4:
    moveTo(b, c, a);
    break;
  case 5:
    moveTo(1 - c, 1 - a, 1 - b);
    break;
  }
}

void Triangle::rotateAround(LatticeCoord pivot, int nTimes60Deg) {
  int sum = pivot.a + pivot.b + pivot.c;
  if (sum < 0 || sum > 2)
    throw std::invalid_argument(
        "Invalid pivot coordinates: a + b + c must equal 0, 1 or 2.");
  if (sum != 0 && nTimes60Deg % 2 != 0)
    throw std::invalid_argument(
        "Rotation around triangle should be even (~120 degree).");
  moveBy(-pivot);
  rotateAroundZero(nTimes60Deg);
  moveBy(pivot);
}
