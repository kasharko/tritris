#include "Triangle.h"

#include <cmath>
#include <initializer_list>
#include <iostream>
#include <memory>
#include <source_location>
#include <stdexcept>
#include <string>
#include <string_view>

namespace {

void expect(bool condition, std::string_view message,
            std::source_location location = std::source_location::current()) {
  if (!condition) {
    throw std::runtime_error(std::string(location.file_name()) + ":" +
                             std::to_string(location.line()) + ": " +
                             std::string(message));
  }
}

template <typename Action>
void expectInvalidArgument(Action action, std::string_view message,
                           std::source_location location =
                               std::source_location::current()) {
  try {
    action();
  } catch (const std::invalid_argument&) {
    return;
  }
  expect(false, message, location);
}

bool near(Point2 actual, Point2 expected) {
  constexpr float tolerance = 1e-6f;
  return std::abs(actual.x - expected.x) <= tolerance &&
         std::abs(actual.y - expected.y) <= tolerance;
}

void constructionAndAccessors() {
  const Triangle down(2, -1, 0);
  const Triangle up(-2, 1, 3, true);
  expect(down.latticeCoord() == LatticeCoord{2, -1, 0}, "down coordinates");
  expect(up.latticeCoord() == LatticeCoord{-2, 1, 3}, "up coordinates");
  expect(!down.isFilled(), "a triangle is empty by default");
  expect(up.isFilled(), "explicitly filled triangle");
  expect(!down.isUp(), "sum one points down");
  expect(up.isUp(), "sum two points up");
}

void invalidConstruction() {
  expectInvalidArgument([] { Triangle triangle(0, 0, 0); },
                        "constructor rejects a vertex");
  expectInvalidArgument([] { Triangle triangle(-2, 1, 0); },
                        "constructor rejects a negative sum");
  expectInvalidArgument([] { Triangle triangle(1, 1, 1); },
                        "constructor rejects a sum above two");
}

void virtualDestructor() {
  struct TrackedTriangle final : Triangle {
    explicit TrackedTriangle(bool& destroyed)
        : Triangle(1, 0, 0), destroyed(destroyed) {}

    ~TrackedTriangle() override { destroyed = true; }

    bool& destroyed;
  };

  bool destroyed = false;
  {
    const std::unique_ptr<Triangle> triangle =
        std::make_unique<TrackedTriangle>(destroyed);
    expect(!destroyed, "object is alive while the owner is in scope");
  }
  expect(destroyed, "base-pointer destruction runs the derived destructor");
}

void cartesianConversion() {
  constexpr float oneSixthRootThree = 0.28867513f;
  expect(near(toCartesian({0, 0, 0}), {0.f, 0.f}), "origin");
  expect(near(toCartesian({1, 0, 0}), {0.5f, -oneSixthRootThree}),
         "first coordinate basis");
  expect(near(toCartesian({0, 1, 0}), {0.f, 0.57735027f}),
         "second coordinate basis");
  expect(near(toCartesian({0, 0, 1}), {-0.5f, -oneSixthRootThree}),
         "third coordinate basis");
  expect(near(toCartesian({2, -1, 0}), {1.f, -1.15470054f}),
         "mixed-sign coordinates");
}

void centers() {
  const Triangle down(2, -1, 0);
  const Triangle up(-2, 1, 3);
  expect(near(down.getCenter(), {1.f, -1.15470054f}), "down center");
  expect(near(up.getCenter(), {-2.5f, 0.28867513f}), "up center");
}

void vertices() {
  const Triangle down(2, -1, 0);
  expect(down.getLeftVertex() == LatticeCoord{1, -1, 0}, "down left vertex");
  expect(down.getRightVertex() == LatticeCoord{2, -1, -1}, "down right vertex");
  expect(down.getVerticalVertex() == LatticeCoord{2, -2, 0}, "bottom vertex");

  const Triangle up(-2, 1, 3);
  expect(up.getLeftVertex() == LatticeCoord{-3, 0, 3}, "up left vertex");
  expect(up.getRightVertex() == LatticeCoord{-2, 0, 2}, "up right vertex");
  expect(up.getVerticalVertex() == LatticeCoord{-3, 1, 2}, "top vertex");
}

void moveToCoordinates() {
  Triangle triangle(1, 0, 0, true);
  triangle.moveTo(-2, 1, 3);
  expect(triangle.latticeCoord() == LatticeCoord{-2, 1, 3}, "replace coordinates");
  expect(triangle.isUp(), "moving to a sum of two changes orientation");
  expect(triangle.isFilled(), "moving preserves fill");
}

void moveToVector() {
  Triangle triangle(-2, 1, 3);
  triangle.moveTo(LatticeCoord{2, -1, 0});
  expect(triangle.latticeCoord() == LatticeCoord{2, -1, 0}, "replace from vector");
  expect(!triangle.isUp(), "moving to a sum of one changes orientation");
  expect(!triangle.isFilled(), "moving preserves empty state");
}

void moveByCoordinates() {
  Triangle triangle(2, -1, 0, true);
  triangle.moveBy(-3, 1, 2);
  expect(triangle.latticeCoord() == LatticeCoord{-1, 0, 2}, "add coordinate offsets");
  expect(triangle.isFilled() && !triangle.isUp(),
         "a zero-sum shift preserves fill and orientation");
}

void moveByVector() {
  Triangle triangle(-2, 1, 3);
  triangle.moveBy(LatticeCoord{3, -2, -1});
  expect(triangle.latticeCoord() == LatticeCoord{1, -1, 2}, "add a vector offset");
  triangle.moveBy(LatticeCoord{0, 0, 0});
  expect(triangle.latticeCoord() == LatticeCoord{1, -1, 2}, "zero shift is identity");
  expect(!triangle.isFilled() && triangle.isUp(),
         "a zero-sum shift preserves empty state and orientation");
}

void originRotations() {
  // Positions around the origin in successive 60-degree steps.
  const LatticeCoord expected[] = {{2, -1, 0}, {2, 1, -1}, {0, 2, -1},
                                  {-1, 2, 1}, {-1, 0, 2}, {1, -1, 2}};
  for (int steps = 1; steps < 6; ++steps) {
    Triangle triangle(2, -1, 0, true);
    triangle.rotateAroundZero(steps);
    expect(triangle.latticeCoord() == expected[steps],
           "coordinates after " + std::to_string(steps) + " steps");
    expect(triangle.isUp() == (steps % 2 == 1), "orientation alternates");
    expect(triangle.isFilled(), "rotation preserves fill");
  }

  Triangle triangle(2, -1, 0);
  triangle.rotateAroundZero(-1);
  expect(triangle.latticeCoord() == expected[5], "negative step reverses direction");
  triangle.rotateAroundZero(13);
  expect(triangle.latticeCoord() == expected[0], "13 steps undo one negative step");

  for (int step = 0; step < 6; ++step) {
    triangle.rotateAroundZero(1);
  }
  expect(triangle.latticeCoord() == expected[0], "six successive steps return home");
}

void originIdentityRotations() {
  for (const int steps : {0, 6, -12}) {
    Triangle triangle(2, -1, 0, true);
    triangle.rotateAroundZero(steps);
    expect(triangle.latticeCoord() == LatticeCoord{2, -1, 0} && triangle.isFilled(),
           "identity rotation preserves coordinates and fill");
  }
}

void vertexPivotRotations() {
  Triangle triangle(2, -1, 0, true);
  const LatticeCoord pivot{1, 1, -2};
  triangle.rotateAround(pivot, 1);
  expect(triangle.latticeCoord() == LatticeCoord{4, 0, -2},
         "60 degrees around a translated vertex");
  expect(triangle.isUp() && triangle.isFilled(), "orientation flips, fill stays");
  triangle.rotateAround(pivot, -1);
  expect(triangle.latticeCoord() == LatticeCoord{2, -1, 0}, "inverse vertex rotation");
}

void trianglePivotRotations() {
  const LatticeCoord pivots[] = {{1, 0, 0}, {1, 1, 0}};
  const LatticeCoord expected[] = {{1, 1, -1}, {1, 2, -2}};
  for (int i = 0; i < 2; ++i) {
    Triangle triangle(2, -1, 0, true);
    triangle.rotateAround(pivots[i], 2);
    expect(triangle.latticeCoord() == expected[i], "120 degrees around a triangle");
    expect(!triangle.isUp() && triangle.isFilled(),
           "120 degrees preserves orientation and fill");
    triangle.rotateAround(pivots[i], -2);
    expect(triangle.latticeCoord() == LatticeCoord{2, -1, 0}, "inverse rotation");
  }
}

void pivotIdentityRotations() {
  for (const LatticeCoord pivot :
       {LatticeCoord{1, 1, -2}, LatticeCoord{1, 0, 0}, LatticeCoord{1, 1, 0}}) {
    for (const int steps : {0, 6, -12}) {
      Triangle triangle(2, -1, 0, true);
      triangle.rotateAround(pivot, steps);
      expect(triangle.latticeCoord() == LatticeCoord{2, -1, 0} && triangle.isFilled(),
             "identity rotation preserves state for every pivot type");
    }
  }
}

void invalidPivotRotations() {
  Triangle triangle(2, -1, 0, true);
  for (const LatticeCoord pivot : {LatticeCoord{-1, 0, 0}, LatticeCoord{1, 1, 1}}) {
    expectInvalidArgument([&] { triangle.rotateAround(pivot, 0); },
                          "invalid pivot rejected even for zero steps");
    expect(triangle.latticeCoord() == LatticeCoord{2, -1, 0} && triangle.isFilled(),
           "invalid pivot leaves the triangle unchanged");
  }
  for (const LatticeCoord pivot : {LatticeCoord{1, 0, 0}, LatticeCoord{1, 1, 0}}) {
    for (const int steps : {1, -1}) {
      expectInvalidArgument([&] { triangle.rotateAround(pivot, steps); },
                            "triangle pivot only allows even steps");
      expect(triangle.latticeCoord() == LatticeCoord{2, -1, 0} && triangle.isFilled(),
             "invalid step count leaves the triangle unchanged");
    }
  }
}

} // namespace

int main() {
  const struct {
    std::string_view name;
    void (*run)();
  } tests[] = {
      {"construction and accessors", constructionAndAccessors},
      {"invalid construction", invalidConstruction},
      {"virtual destructor", virtualDestructor},
      {"Cartesian conversion", cartesianConversion},
      {"centers", centers},
      {"vertices", vertices},
      {"moveTo with coordinates", moveToCoordinates},
      {"moveTo with vector", moveToVector},
      {"moveBy with coordinates", moveByCoordinates},
      {"moveBy with vector", moveByVector},
      {"origin rotations", originRotations},
      {"origin identity rotations", originIdentityRotations},
      {"vertex pivot rotations", vertexPivotRotations},
      {"triangle pivot rotations", trianglePivotRotations},
      {"pivot identity rotations", pivotIdentityRotations},
      {"invalid pivot rotations", invalidPivotRotations},
  };

  int failures = 0;
  for (const auto& test : tests) {
    try {
      test.run();
      std::cout << "PASS " << test.name << '\n';
    } catch (const std::exception& error) {
      ++failures;
      std::cerr << "FAIL " << test.name << ": " << error.what() << '\n';
    }
  }
  return failures == 0 ? 0 : 1;
}
