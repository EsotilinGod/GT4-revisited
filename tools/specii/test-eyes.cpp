#include "gt4r/race/drive_camera.h"

#include "gt4r/app/reflection_budget.h"
#include <array>
#include <cassert>
#include <cmath>

using namespace gt4r::race;
namespace render = gt3r::render;
using Camera = DriveCamera;

int main() {
    assert(Camera::next_view(Camera::kViews, Camera::kRoof) == Camera::kInCar);
    assert(Camera::next_view(Camera::kInteriorViews, Camera::kRoof) == Camera::kDriverEyes);
    assert(Camera::next_view(Camera::kInteriorViews, Camera::kDriverEyes) == Camera::kInterior);
    gt4r::ReflectionBudget budget;
    std::uint64_t now = 1;
    for (int i = 0; i < 100; ++i) assert(!budget.reuse(now += 16666667, true));
    int skips = 0;
    bool previous = false;
    for (int i = 0; i < 100; ++i) {
        const bool skip = budget.reuse(now += 22000000, true);
        assert(!skip || !previous);
        previous = skip;
        skips += skip;
    }
    assert(skips == 49);
    for (int i = 0; i < 40; ++i) budget.reuse(now += 16666667, true);
    assert(!budget.reuse(now += 16666667, true));
    for (int i = 0; i < 8; ++i) budget.reuse(now += 22000000, true);
    assert(!budget.reuse(now += 22000000, false));
    assert(!budget.reuse(now += 22000000, true));
    assert(Camera::next_view(Camera::kInteriorViews, Camera::kInterior) == Camera::kInCar);

    CarState car{};
    car.right = {-1, 0, 0};
    const render::Mat4 body = render::translate({20, 4, -5}) * render::rotate_y(3.14159265f);
    const std::array<CameraMount, 1> mounts{{{{0, 1, 0.2f}, 0, 0, 0, 2.05f, 5}}};
    Camera camera;
    camera.reset(car);
    const auto subject = camera.pose(car, body, mounts, Camera::kInCar, false);
    const auto fallback = camera.pose(car, body, mounts, Camera::kInterior, false);
    assert(subject.body_hidden && !subject.pilot_view);
    assert(!fallback.body_hidden && fallback.pilot_view && fallback.heard_in_car);
    assert(fallback.near < subject.near);
    assert(fallback.eye.x == subject.eye.x && fallback.eye.y == subject.eye.y && fallback.eye.z == subject.eye.z);
    for (float side : {-0.35f, 0.35f}) {
        const render::Vec3 eyes{side, 1.12f, 0.6f};
        const auto expected = body.transform_point(eyes);
        for (bool back : {false, true}) {
            const auto level = camera.pose(car, body, mounts, Camera::kDriverEyes, back, eyes);
            assert(level.pilot_view && !level.body_hidden && level.heard_in_car);
            const auto wide = back ? expected : body.transform_point(eyes + render::Vec3{0, -0.03f, 0.16f});
            assert(render::length(level.eye - wide) < 1e-5f);
            const auto road = level.view.transform_point(level.eye + render::Vec3{0, 0, back ? -10.0f : 10.0f});
            assert(road.z < -9.0f && (back ? std::fabs(road.y) < 1e-4f : road.y > 1.5f));
            assert(level.fovy() > subject.fovy());
            const auto hub = eyes + render::Vec3{0, -0.34f, -0.5f};
            const auto framed = camera.pose(car, body, mounts, Camera::kDriverEyes, back, eyes, hub);
            const auto center = framed.view.transform_point(body.transform_point(hub));
            if (!back) {
                assert(center.z < 0 && std::abs(center.y / center.z) < std::tan(framed.fovy() / 2));
                const auto screen_y = [&](render::Vec3 point) {
                    const auto v = framed.view.transform_point(body.transform_point(point));
                    assert(-v.z > framed.near);
                    return 0.5f + 0.5f * v.y / (v.z * std::tan(framed.fovy() * 0.5f));
                };
                assert(screen_y(hub) > 0.70f && screen_y(hub) < 0.82f);
                assert(screen_y(hub + render::Vec3{0, 0.18f, 0}) > 0.48f);
                assert(screen_y(hub + render::Vec3{0, -0.18f, 0}) < 1.0f);
                assert(screen_y(eyes + render::Vec3{0, 0, -100}) > 0.30f);
            } else assert(framed.view.m == level.view.m);
            const auto pose = camera.pose(car, body, mounts, Camera::kInterior, back, eyes);
            assert(pose.eye.x == expected.x && pose.eye.y == expected.y && pose.eye.z == expected.z);
            const auto horizon = pose.view.transform_point(pose.eye + render::Vec3{0, 0, back ? -10.0f : 10.0f});
            assert(horizon.z < -9.0f);
            assert(back ? std::fabs(horizon.y) < 1e-4f : horizon.y > 0.5f);
        }
        const auto standard = camera.pose(car, body, mounts, Camera::kInCar, false, eyes);
        assert(standard.view.m == subject.view.m);
    }
}
