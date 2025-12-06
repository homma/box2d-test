#include <box2d/box2d.h>
#include <print>

auto main() -> int {

  // ### create a world ###

  // a temporary world definition
  auto world_def = b2DefaultWorldDef();

  // set gravity
  world_def.gravity = (b2Vec2){0.0f, -10.0f};

  // [object]
  // create a world object
  // world_def is no longer necessary after this
  auto world_id = b2CreateWorld(&world_def);

  // ### create a ground box ###

  // # body

  // create a body definition
  auto ground_body_def = b2DefaultBodyDef();

  // set position
  ground_body_def.position = (b2Vec2){0.0f, -10.0f};

  // [body]
  // create a ground object
  // ground_body_def is no longer necessary after this
  auto ground_id = b2CreateBody(world_id, &ground_body_def);

  // # shape

  // create a ground polygon
  // width: 50.0f x2 meters
  // height: 10.0f x2 meters
  auto ground_box = b2MakeBox(50.0f, 10.0f);

  // create a default shape
  auto ground_shape_def = b2DefaultShapeDef();

  // [shape]
  // create a ground shape
  // shape belongs to a body
  b2CreatePolygonShape(ground_id, &ground_shape_def, &ground_box);

  // ### create a dynamic body ###

  // # body

  // create a body definition
  auto body_def = b2DefaultBodyDef();

  // change type from static (default) to dynamic
  body_def.type = b2_dynamicBody;

  // set position
  body_def.position = (b2Vec2){0.0f, 4.0f};

  // [body]
  auto body_id = b2CreateBody(world_id, &body_def);

  // # shape

  // create a polygon
  auto dynamic_box = b2MakeBox(1.0f, 1.0f);

  // create a default shape
  auto shape_def = b2DefaultShapeDef();

  // set density and friction of the shape
  shape_def.density = 1.0f;
  shape_def.material.friction = 0.3f;

  // [shape]
  b2CreatePolygonShape(body_id, &shape_def, &dynamic_box);

  // ### simulate the world ###

  // fps
  auto time_step = 1.0f / 60.0f;

  // number of sub-steps to solve constraints
  auto substep_count = 4;

  std::println("x    y    rotation(rad)");
  for (auto i = 0; i < 90; ++i) {
    b2World_Step(world_id, time_step, substep_count);
    auto position = b2Body_GetPosition(body_id);
    auto rotation = b2Body_GetRotation(body_id);
    std::println("{:4.2f} {:4.2f} {:4.2f}", position.x, position.y,
                 b2Rot_GetAngle(rotation));
  }

  // ### clean up ###

  // destroy the world including bodies and shapes
  b2DestroyWorld(world_id);
}
