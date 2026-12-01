#pragma once

#include "Geometry.h"

/**
 * @brief Represents 2D equilateral triangle with cubic coordinates (a, b, c).
 */
class Triangle {
private:
  int a, b, c;
  bool filled;

public:
  /**
   * @brief Constructs a triangle from 3 cubic coordinates.
   *
   * @param a coordinate 'a' (increases from top-left to bottom-right).
   * @param b coordinate 'b' (increases from top-right to bottom-left).
   * @param c coordinate 'c' (increases vertically from bottom to top).
   * @param filled used to control whether it's empty in a grid.
   * @throws std::invalid_argument if a+b+c aren't equal to 1 or 2.
   */
  Triangle(int a, int b, int c, bool filled = false);

  virtual ~Triangle();

  bool isFilled() const { return filled; }

  /**
   * @brief True if the triangle points up.
   */
  bool isUp() const { return a + b + c == 2; }

  /**
   * @brief Builds LatticeCoord out of the coordinates.
   */
  LatticeCoord latticeCoord() const { return {a, b, c}; }

  /**
   * @brief Returns cartesian coordinates of the triangle center.
   */
  Point2 getCenter() const;

  LatticeCoord getLeftVertex() const;

  LatticeCoord getRightVertex() const;

  /**
   * @brief Top vertex if isUp(), otherwise bottom vertex.
   */
  LatticeCoord getVerticalVertex() const;

  /**
   * @brief Changes coordinates to the new values.
   */
  void moveTo(int a, int b, int c) {
    this->a = a;
    this->b = b;
    this->c = c;
  };

  void moveTo(LatticeCoord coord) { moveTo(coord.a, coord.b, coord.c); }

  /**
   * @brief Shifts coordinates by the argument values.
   */
  void moveBy(int a, int b, int c) {
    moveTo(this->a + a, this->b + b, this->c + c);
  };

  void moveBy(LatticeCoord v) { moveTo(latticeCoord() + v); };

  /**
   * @brief Rotates triangle around (0, 0, 0) vertex by n*60 grad.
   * @param nTimes60Deg number of times the triangle will be rotated by 60
   * grad.
   */
  void rotateAroundZero(int nTimes60Deg);

  /**
   * @brief Rotates around a vertex or triangle.
   * @param pivot vertex or triangle to rotate around.
   * @param nTimes60Deg number of times the triangle will be rotated by 60
   * grad.
   * @throws std::invalid_argument if a+b+c aren't equal to 0, 1 or 2.
   * @throws std::invalid_argument if pivot is a triangle and nTimes60Deg is
   * odd.
   */
  void rotateAround(LatticeCoord pivot, int nTimes60Deg);
};
