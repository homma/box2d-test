#include <array>
#include <box2d/box2d.h>
#include <raylib.h>

struct PhysicsBox {
  b2BodyId id;
  float width;
  float height;
  Color color;

  auto init(b2WorldId world_id, b2BodyType type, float left, float top,
            float width, float height, Color color) -> void;
  auto draw() -> void;
};

auto PhysicsBox::init(b2WorldId world_id, b2BodyType type, float left,
                      float top, float width, float height, Color color)
    -> void {
  auto body_def = b2DefaultBodyDef();
  body_def.type = type;
  body_def.position = b2Vec2{left, top};

  this->id = b2CreateBody(world_id, &body_def);
  this->width = width;
  this->height = height;

  auto shape_def = b2DefaultShapeDef();
  auto box_poly = b2MakeBox(width / 2.0, height / 2.0);
  b2CreatePolygonShape(this->id, &shape_def, &box_poly);

  this->color = color;
}

auto PhysicsBox::draw() -> void {
  // get position
  auto offset_left = -this->width / 2.0f;
  auto offset_top = -this->height / 2.0f;
  auto offset = b2Vec2{offset_left, offset_top};
  auto p = b2Body_GetWorldPoint(this->id, offset);

  // get rotation angle
  auto rotation = b2Body_GetRotation(this->id);
  auto radians = b2Rot_GetAngle(rotation);
  auto degrees = RAD2DEG * radians;

  // draw box
  auto origin = Vector2{0.0, 0.0};
  auto rec = Rectangle{p.x, p.y, this->width, this->height};
  DrawRectanglePro(rec, origin, degrees, this->color);

  // draw inner box
  auto rec2 = Rectangle{p.x, p.y, this->width / 2.0f, this->height / 2.0f};
  DrawRectanglePro(rec2, origin, degrees, LIGHTGRAY);
}

const auto ground_count = 14;
const auto box_count = 10;

auto main() -> int {
  // create a window
  auto win_width = 1920;
  auto win_height = 1080;
  auto win_title = "box2d-raylib";
  InitWindow(win_width, win_height, win_title);

  SetTargetFPS(60);

  // set units
  auto one_meter = 100.0;
  auto length_units_per_meter = one_meter;
  b2SetLengthUnitsPerMeter(length_units_per_meter);

  // create a world
  auto world_def = b2DefaultWorldDef();

  // set gravity
  // upward gravity to convert b2d world coordinate to raylib one
  world_def.gravity.y = 9.8f * length_units_per_meter;

  auto world_id = b2CreateWorld(&world_def);

  // create the ground
  std::array<PhysicsBox, ground_count> grounds;
  auto ground_width = one_meter;
  auto ground_height = one_meter;
  auto ground_x = 300;
  for (auto &body : grounds) {
    auto top = win_height - ground_height / 2.0 - 100.0;
    auto type = b2_staticBody;
    body.init(world_id, type, ground_x, top, ground_width, ground_height,
              BROWN);

    ground_x += ground_width;
  }

  // create boxes
  std::array<PhysicsBox, box_count> boxes;
  auto box_width = one_meter;
  auto box_height = one_meter;
  auto box_x = 400;
  auto idx = 0;
  for (auto i = 0; i < 4; ++i) {
    auto ground_top = win_height - ground_width / 2.0f - 100.f;
    auto y = win_height - ground_top - (1 + 1.24 * i) * box_height - 20.0f;

    for (int j = i; j < 4; ++j) {
      auto x = win_width / 2.0f + (3.0f * j - i - 3.0f) * box_width / 2.0f;
      auto type = b2_dynamicBody;
      boxes[idx].init(world_id, type, x, y, box_width, box_height, BLUE);

      idx += 1;
    }
  }

  while (not WindowShouldClose()) {
    auto substep_count = 4;
    auto delta_time = GetFrameTime();
    b2World_Step(world_id, delta_time, substep_count);

    BeginDrawing();

    ClearBackground(WHITE);

    // draw grounds
    for (auto &body : grounds) {
      body.draw();
    }

    // draw boxes
    for (auto &body : boxes) {
      body.draw();
    }

    EndDrawing();
  }
}
