#include "deps/fossil/common/feature_macros.h"
#include "deps/fossil/common/config.h"

#include "deps/fossil/assets/assets.h"
#include "deps/fossil/file_io/file_io.h"
#include "deps/fossil/logger/logger.h"
#define FSL_MATH_INCLUDE_ALL
#include "deps/fossil/math/math.h"
#include "deps/fossil/math/vector.h"
#include "deps/fossil/memory/memory.h"
#include "deps/fossil/physics/collision.h"
#include "deps/fossil/physics/transform.h"
#include "deps/fossil/serialization/serialization.h"
#include "deps/fossil/string/string.h"
#include "deps/fossil/time/time.h"

#include "chunking/chunking.h"
#include "settings/settings.h"

#include "h/main.h"
#include "h/config_internal.h"
#include "h/common.h"
#include "h/diagnostics.h"
#include "h/player.h"
#include "h/world.h"
#include "h/serialization/file_format_player_state.h"
#include "h/serialization/serialization.h"

#include <stdio.h>

/**
 *  @internal
 *
 *  @brief handle player being near or past a world edge.
 *
 *  - teleport player to the other side of the world if they cross a world edge.
 *  - adjust player chunk delta so it looks natural to the chunking system,
 *    since if player chunk delta is too big, the chunk system will dump all
 *    chunks and parse them again.
 */
static void player_world_overflow_update(struct player *p);

u32 player_init(struct player *p, const str *name)
{
    struct player noplayer = {0};

    *p = noplayer;

    if (fsl_mesh_load(&p->mesh, "Player", "player", "player.obj", GAME_DIR_NAME_MODELS) != FSL_ERR_SUCCESS)
        return *GAME_ERR;

    snprintf(p->state.name, FSL_ID_CAP, "%s", name);
    p->size.x = 0.6f;
    p->size.y = 0.6f;
    p->size.z = 1.8f;
    p->state.transform.scale.x = 1.0;
    p->state.transform.scale.y = 1.0;
    p->state.transform.scale.z = 1.0;
    p->eye_height = PLAYER_EYE_HEIGHT;

    fsl_kinematics_mass_set(&p->state.kn, 4.0);
    p->physics_material = fsl_physics_material_init(0.0, 0.0, 0.0,
            PLAYER_DRAG_DEFAULT, PLAYER_DRAG_DEFAULT, 0.0, 0.0);
    p->physics_material_fly = fsl_physics_material_init(0.0, 0.0, 0.0,
            PLAYER_DRAG_FLYING, PLAYER_DRAG_FLYING, PLAYER_DRAG_FLYING_V, 0.0);
    p->physics_material_fly_natural = fsl_physics_material_init(0.0, 0.0, 0.0,
            PLAYER_DRAG_FLY_NATURAL, PLAYER_DRAG_FLY_NATURAL, PLAYER_DRAG_FLY_NATURAL, 0.0);

    p->camera_distance = SET_CAMERA_DISTANCE_MAX;
    p->state.health = 100.0f;
    p->state.camera_mode = PLAYER_CAMERA_MODE_1ST_PERSON;

    p->state.hotbar_slots[0].id = BLOCK_GRASS;
    p->state.hotbar_slots[1].id = BLOCK_DIRT;
    p->state.hotbar_slots[2].id = BLOCK_STONE;
    p->state.hotbar_slots[3].id = BLOCK_SAND;
    p->state.hotbar_slots[4].id = BLOCK_GLASS;
    p->state.hotbar_slots[5].id = BLOCK_WOOD_OAK_LOG;
    p->state.hotbar_slots[6].id = BLOCK_WOOD_BIRCH_LOG;
    p->state.hotbar_slots[7].id = BLOCK_WOOD_CHERRY_LOG;

    p->state.hotbar_slots[0].count = 1;
    p->state.hotbar_slots[1].count = 3;
    p->state.hotbar_slots[2].count = 1;
    p->state.hotbar_slots[3].count = 1;
    p->state.hotbar_slots[4].count = 1;
    p->state.hotbar_slots[5].count = 1;
    p->state.hotbar_slots[6].count = 1;
    p->state.hotbar_slots[7].count = 1;

    p->camera.fovy = settings.fov;
    p->camera.fovy_smooth = 0.0f;
    p->camera.ratio = (f32)render->size.x / render->size.y;
    p->camera.far = FSL_CAMERA_CLIP_FAR_OPTIMAL;
    p->camera.near = FSL_CAMERA_CLIP_NEAR_DEFAULT;

    p->camera_hud.fovy = (f32)SET_FOV_DEFAULT;
    p->camera_hud.fovy_smooth = (f32)SET_FOV_DEFAULT;
    p->camera_hud.ratio = (f32)render->size.x / render->size.y;
    p->camera_hud.far = FSL_CAMERA_CLIP_FAR_UI;
    p->camera_hud.near = FSL_CAMERA_CLIP_NEAR_DEFAULT;

    *GAME_ERR = FSL_ERR_SUCCESS;
    return *GAME_ERR;
}

void player_update(struct player *p, f64 dt)
{
    fsl_physics_force *force = &p->force;
    fsl_physics_material *material = &p->physics_material;
    fsl_physics_material *material_fly = &p->physics_material_fly;

    p->state.flag &= ~FLAG_PLAYER_CAN_JUMP;
    p->acceleration_rate = PLAYER_ACCELERATION_WALK;
    p->camera.fovy = settings.fov;

    /* ---- player flags ---------------------------------------------------- */

    if (p->state.flag & FLAG_PLAYER_FLYING)
    {
        force = &p->force_fly;
        material = &p->physics_material_fly;
        p->kn_forces[ENTITY_KINEMATICS_ENV].acceleration.z = 0.0;
        p->kn_forces[ENTITY_KINEMATICS_ENV].velocity.z = 0.0;
        p->acceleration_rate = PLAYER_ACCELERATION_FLY;

        if (p->state.flag & FLAG_PLAYER_CINEMATIC_MOTION)
        {
            material = &p->physics_material_fly_natural;
            material_fly = &p->physics_material_fly_natural;
        }

        p->camera.fovy += 10.0f;

        if (p->state.flag & FLAG_PLAYER_SPRINTING)
        {
            p->acceleration_rate = PLAYER_ACCELERATION_FLY_FAST;
            p->camera.fovy += 10.0f;
        }
    }
    else
    {
        p->kn_forces[ENTITY_KINEMATICS_ENV].acceleration.z =
            world_curr.state.gravity.z * p->state.kn.mass;

        if (p->state.flag & FLAG_PLAYER_SNEAKING)
            p->acceleration_rate = PLAYER_ACCELERATION_SNEAK;
        else if (p->state.flag & FLAG_PLAYER_SPRINTING)
        {
            p->acceleration_rate = PLAYER_ACCELERATION_SPRINT;
            p->camera.fovy += 5.0f;
        }
    }

    if (p->state.flag & FLAG_PLAYER_ZOOMER && p->camera.zoom)
        p->camera.fovy = settings.fov - p->camera.zoom;

    force->x *= p->acceleration_rate * material->drag.x;
    force->y *= p->acceleration_rate * material->drag.y;
    force->z *= p->acceleration_rate * material->drag.z;

    fsl_kinematics_update_v3f64(&p->kn_forces[ENTITY_KINEMATICS_CONTROL], p->force,
            &p->physics_material, p->state.kn.mass_inv, dt);
    fsl_kinematics_update_v3f64(&p->kn_forces[ENTITY_KINEMATICS_CONTROL_FLY], p->force_fly,
            material_fly, p->state.kn.mass_inv, dt);
    fsl_kinematics_update_v3f64(&p->kn_forces[ENTITY_KINEMATICS_ENV],
            p->kn_forces[ENTITY_KINEMATICS_ENV].acceleration,
            &world_curr.state.physics_material, p->state.kn.mass_inv, dt);

    p->state.kn.velocity = fsl_kinematics_velocity_get(p->kn_forces, ENTITY_KINEMATICS_COUNT);
    p->state.transform.pos.x += p->state.kn.velocity.x * dt;
    p->state.transform.pos.y += p->state.kn.velocity.y * dt;
    p->state.transform.pos.z += p->state.kn.velocity.z * dt;

    p->state.kn.speed = fsl_len_v3f64(p->state.kn.velocity);
    if (p->state.kn.speed > FSL_EPSILON)
        p->camera.fovy += p->state.kn.speed * 0.03f;
    p->camera.fovy = fsl_clamp_f32(p->camera.fovy, 1.0f, SET_FOV_MAX);
    p->camera.fovy_smooth = fsl_lerp_exp_f32(p->camera.fovy_smooth, p->camera.fovy,
                SET_LERP_SPEED_FOV_MODE, dt);

    player_bounding_box_update(p);
    if (MODE_INTERNAL_COLLIDE)
        player_collision_update(p, dt);
    player_world_overflow_update(p);
}

void player_collision_update(struct player *p, f64 dt)
{
    struct chunk *ch = NULL;
    u16 *block = NULL;
    f64 speed;
    v3f64 velocity = {0};
    v3f64 displacement = {0};
    fsl_physics_material *block_physics_material = NULL;
    fsl_bounding_box block_box = {0};
    fsl_bounding_box collision_capsule = {0};
    i32 i = 0;
    i32 j = 0;
    i32 x = 0;
    i32 y = 0;
    i32 z = 0;
    v3i32 MIN = {0};
    v3i32 MAX = {0};
    v3i32 START = {0};
    v3i32 INCREMENT = {1, 1, 1};
    b8 resolved = TRUE;
    u32 max_axis = 0;

    velocity.x = p->state.kn.velocity.x;
    velocity.y = p->state.kn.velocity.y;
    velocity.z = p->state.kn.velocity.z;
    displacement.x = velocity.x * dt;
    displacement.y = velocity.y * dt;
    displacement.z = velocity.z * dt;
    collision_capsule = make_collision_capsule(p->state.bbox, p->state.ch, displacement);
    MIN.x = (i32)collision_capsule.pos.x;
    MIN.y = (i32)collision_capsule.pos.y;
    MIN.z = (i32)collision_capsule.pos.z;
    MAX.x = (i32)(collision_capsule.pos.x + collision_capsule.size.x);
    MAX.y = (i32)(collision_capsule.pos.y + collision_capsule.size.y);
    MAX.z = (i32)(collision_capsule.pos.z + collision_capsule.size.z);

    if (displacement.x < 0.0)
    {
        START.x = MAX.x - 1;
        INCREMENT.x = -1;
    }
    else START.x = MIN.x;

    if (displacement.y < 0.0)
    {
        START.y = MAX.y - 1;
        INCREMENT.y = -1;
    }
    else START.y = MIN.y;

    if (displacement.z < 0.0)
    {
        START.z = MAX.z - 1;
        INCREMENT.z = -1;
    }
    else START.z = MIN.z;

    for (i = 0; i < 2 && resolved; ++i)
    {
        resolved = FALSE;
        for (z = START.z; z >= MIN.z && z < MAX.z; z += INCREMENT.z)
        {
            for (y = START.y; y >= MIN.y && y < MAX.y; y += INCREMENT.y)
            {
                for (x = START.x; x >= MIN.x && x < MAX.x; x += INCREMENT.x)
                {
                    ch = chunk_resolved_get(settings.chunk_tab_center, x, y, z);
                    if (!ch || !(ch->flag & FLAG_CHUNK_GENERATED))
                        continue;

                    block = block_resolved_get(ch, x, y, z);
                    if (!block || !*block)
                        continue;

                    block_box.pos.x = (f64)(ch->pos_world.x * CHUNK_DIAMETER +
                            fsl_mod_i32(x, CHUNK_DIAMETER));
                    block_box.pos.y = (f64)(ch->pos_world.y * CHUNK_DIAMETER +
                            fsl_mod_i32(y, CHUNK_DIAMETER));
                    block_box.pos.z = (f64)(ch->pos_world.z * CHUNK_DIAMETER +
                            fsl_mod_i32(z, CHUNK_DIAMETER));
                    block_box.size.x = 1.0;
                    block_box.size.y = 1.0;
                    block_box.size.z = 1.0;

                    p->collision_info = fsl_swept_aabb_get(p->state.bbox, block_box, displacement);
#if 0 /* TODO: fix Swept AABB collision resolution getting stuck in blocks */
                    if (p->collision_info.hit)
#endif /* temp disable */
                    if (fsl_is_intersect_aabb(p->state.bbox, block_box))
                    {
                        /* ---- resolution ---------------------------------- */

                        p->state.transform.pos.x += displacement.x * p->collision_info.entry_time +
                            p->collision_info.normal.x * FSL_COLLISION_EPSILON;
                        p->state.transform.pos.y += displacement.y * p->collision_info.entry_time +
                            p->collision_info.normal.y * FSL_COLLISION_EPSILON;
                        p->state.transform.pos.z += displacement.z * p->collision_info.entry_time +
                            p->collision_info.normal.z * FSL_COLLISION_EPSILON;

                        if (p->collision_info.slide)
                        {
                            displacement.x -= p->collision_info.dot * p->collision_info.normal.x;
                            displacement.y -= p->collision_info.dot * p->collision_info.normal.y;
                            displacement.z -= p->collision_info.dot * p->collision_info.normal.z;

                            for (j = 0; j < ENTITY_KINEMATICS_COUNT; ++j)
                            {
                                p->collision_info.dot =
                                    fsl_dot_v3f64(p->kn_forces[j].velocity, p->collision_info.normal);
                                p->kn_forces[j].velocity.x -=
                                    p->collision_info.dot * p->collision_info.normal.x;
                                p->kn_forces[j].velocity.y -=
                                    p->collision_info.dot * p->collision_info.normal.y;
                                p->kn_forces[j].velocity.z -=
                                    p->collision_info.dot * p->collision_info.normal.z;
                            }
                        }

                        p->state.transform.pos.x -= displacement.x * p->collision_info.entry_time;
                        p->state.transform.pos.y -= displacement.y * p->collision_info.entry_time;
                        p->state.transform.pos.z -= displacement.z * p->collision_info.entry_time;

                        p->state.kn.velocity = fsl_kinematics_velocity_get(p->kn_forces, ENTITY_KINEMATICS_COUNT);

                        if (p->collision_info.normal.z > 0.0)
                        {
                            if (!(p->state.flag & FLAG_PLAYER_CINEMATIC_MOTION))
                                p->state.flag &= ~FLAG_PLAYER_FLYING;
                            p->state.flag |= FLAG_PLAYER_CAN_JUMP;

                            block_physics_material = &hhc_block_buf[GET_BLOCK_ID(*block)].physics_material;
                        }

                        player_bounding_box_update(p);

                        speed = p->state.kn.speed;
                        p->state.kn.speed = fsl_len_v3f64(p->state.kn.velocity);
#if MODE_INTERNAL_DIE
                        speed -= p->state.kn.speed;
                        if (speed > PLAYER_COLLISION_DAMAGE_THRESHOLD)
                        {
                            p->state.health -= speed;

                            if (p->state.health <= 0.0 && !(p->state.flag & FLAG_PLAYER_DEAD))
                            {
                                max_axis = fsl_max_axis_v3f64(p->collision_info.normal);
                                if (max_axis == 1 || max_axis == 2)
                                    p->death = PLAYER_DEATH_REASON_COLLISION_WALL;
                                else if (max_axis == 3)
                                {
                                    if (p->collision_info.normal.z > 0.0)
                                        p->death = PLAYER_DEATH_REASON_COLLISION_FLOOR;
                                    else
                                        p->death = PLAYER_DEATH_REASON_COLLISION_CEILING;
                                }

                                player_kill(p);
                            }
                        }
#endif /* MODE_INTERNAL_DIE */

                        resolved = TRUE;
                    }
                }
            }
        }
    }
}

void player_bounding_box_update(struct player *p)
{
    p->state.bbox.pos.x = p->state.transform.pos.x - p->size.x * 0.5f;
    p->state.bbox.pos.y = p->state.transform.pos.y - p->size.y * 0.5f;
    p->state.bbox.pos.z = p->state.transform.pos.z;
    p->state.bbox.size.x = p->size.x;
    p->state.bbox.size.y = p->size.y;
    p->state.bbox.size.z = p->size.z;
}

fsl_bounding_box make_collision_capsule(fsl_bounding_box b, v3i32 ch, v3f64 velocity)
{
    const f64 PADDING = 1.0f;
    v3f64 pos = {0};
    v3f64 size = {0};
    v3f64 delta = {0};
    fsl_bounding_box result = {0};

    if (velocity.x > 0.0f)
    {
        pos.x = b.pos.x - b.size.x * 0.5f - PADDING;
        delta.x = pos.x - ceil(pos.x);
        size.x = b.size.x + velocity.x + delta.x + PADDING * 2.0f + 1.0f;
    }
    else
    {
        pos.x = b.pos.x + velocity.x - b.size.x * 0.5f - PADDING;
        delta.x = pos.x - ceil(pos.x);
        size.x = b.size.x - velocity.x + delta.x + PADDING * 2.0f + 1.0f;
    }

    if (velocity.y > 0.0f)
    {
        pos.y = b.pos.y - b.size.y * 0.5f - PADDING;
        delta.y = pos.y - ceil(pos.y);
        size.y = b.size.y + velocity.y + delta.y + PADDING * 2.0f + 1.0f;
    }
    else
    {
        pos.y = b.pos.y + velocity.y - b.size.y * 0.5f - PADDING;
        delta.y = pos.y - ceil(pos.y);
        size.y = b.size.y - velocity.y + delta.y + PADDING * 2.0f + 1.0f;
    }

    if (velocity.z > 0.0f)
    {
        pos.z = b.pos.z - PADDING;
        delta.z = pos.z - ceil(pos.z);
        size.z = b.size.z + velocity.z + delta.z + PADDING * 2.0f + 1.0f;
    }
    else
    {
        pos.z = b.pos.z + velocity.z - PADDING;
        delta.z = pos.z - ceil(pos.z);
        size.z = b.size.z - velocity.z + delta.z + PADDING * 2.0f + 1.0f;
    }

    result.pos.x = floor(pos.x) - ch.x * CHUNK_DIAMETER;
    result.pos.y = floor(pos.y) - ch.y * CHUNK_DIAMETER;
    result.pos.z = floor(pos.z) - ch.z * CHUNK_DIAMETER;
    result.size.x = ceil(size.x);
    result.size.y = ceil(size.y);
    result.size.z = ceil(size.z);
    return result;
}

static void player_world_overflow_update(struct player *p)
{
    i64 diameter = WORLD_DIAMETER * CHUNK_DIAMETER;
    i64 diamerer_v = WORLD_DIAMETER_VERTICAL * CHUNK_DIAMETER;
    i64 margin = WORLD_RADIUS * CHUNK_DIAMETER - WORLD_MARGIN * CHUNK_DIAMETER;
    i64 margin_v = WORLD_RADIUS_VERTICAL * CHUNK_DIAMETER - WORLD_MARGIN * CHUNK_DIAMETER;
    i64 edge = WORLD_RADIUS * CHUNK_DIAMETER + CHUNK_DIAMETER;
    i64 edge_v = WORLD_RADIUS_VERTICAL * CHUNK_DIAMETER + CHUNK_DIAMETER;
    v3f64 world_volume_min =
    {
        -(f64)(WORLD_DIAMETER * CHUNK_DIAMETER),
        -(f64)(WORLD_DIAMETER * CHUNK_DIAMETER),
        -(f64)(WORLD_DIAMETER_VERTICAL * CHUNK_DIAMETER)
    };
    v3f64 world_volume_max =
    {
        (f64)(WORLD_DIAMETER * CHUNK_DIAMETER),
        (f64)(WORLD_DIAMETER * CHUNK_DIAMETER),
        (f64)(WORLD_DIAMETER_VERTICAL * CHUNK_DIAMETER)
    };

    if (!fsl_is_in_bounds_v3f64(p->state.transform.pos, world_volume_min, world_volume_max))
        player_spawn(p, FALSE);

    /* ---- world margin tagging -------------------------------------------- */

    if (p->state.transform.pos.x > margin)
        p->state.flag |= FLAG_PLAYER_OVERFLOW_X | FLAG_PLAYER_OVERFLOW_PX;
    else if (p->state.transform.pos.x < -margin)
    {
        p->state.flag |= FLAG_PLAYER_OVERFLOW_X;
        p->state.flag &= ~FLAG_PLAYER_OVERFLOW_PX;
    }
    else p->state.flag &= ~(FLAG_PLAYER_OVERFLOW_X | FLAG_PLAYER_OVERFLOW_PX);

    if (p->state.transform.pos.y > margin)
        p->state.flag |= FLAG_PLAYER_OVERFLOW_Y | FLAG_PLAYER_OVERFLOW_PY;
    else if (p->state.transform.pos.y < -margin)
    {
        p->state.flag |= FLAG_PLAYER_OVERFLOW_Y;
        p->state.flag &= ~FLAG_PLAYER_OVERFLOW_PY;
    }
    else p->state.flag &= ~(FLAG_PLAYER_OVERFLOW_Y | FLAG_PLAYER_OVERFLOW_PY);

    if (p->state.transform.pos.z > margin_v)
        p->state.flag |= FLAG_PLAYER_OVERFLOW_Z | FLAG_PLAYER_OVERFLOW_PZ;
    else if (p->state.transform.pos.z < -margin_v)
    {
        p->state.flag |= FLAG_PLAYER_OVERFLOW_Z;
        p->state.flag &= ~FLAG_PLAYER_OVERFLOW_PZ;
    }
    else p->state.flag &= ~(FLAG_PLAYER_OVERFLOW_Z | FLAG_PLAYER_OVERFLOW_PZ);

    /* ---- overflow edge teleportation ------------------------------------- */

    if (p->state.transform.pos.x > edge)
    {
        p->state.transform.pos.x -= diameter;
        p->state.ch_delta.x -= WORLD_DIAMETER;
    }
    if (p->state.transform.pos.x < -edge)
    {
        p->state.transform.pos.x += diameter;
        p->state.ch_delta.x += WORLD_DIAMETER;
    }
    if (p->state.transform.pos.y > edge)
    {
        p->state.transform.pos.y -= diameter;
        p->state.ch_delta.y -= WORLD_DIAMETER;
    }
    if (p->state.transform.pos.y < -edge)
    {
        p->state.transform.pos.y += diameter;
        p->state.ch_delta.y += WORLD_DIAMETER;
    }
    if (p->state.transform.pos.z > edge_v)
    {
        p->state.transform.pos.z -= diamerer_v;
        p->state.ch_delta.z -= WORLD_DIAMETER_VERTICAL;
    }
    if (p->state.transform.pos.z < -edge_v)
    {
        p->state.transform.pos.z += diamerer_v;
        p->state.ch_delta.z += WORLD_DIAMETER_VERTICAL;
    }

    p->state.ch.x = (i32)fsl_floor_f32(p->state.transform.pos.x / CHUNK_DIAMETER);
    p->state.ch.y = (i32)fsl_floor_f32(p->state.transform.pos.y / CHUNK_DIAMETER);
    p->state.ch.z = (i32)fsl_floor_f32(p->state.transform.pos.z / CHUNK_DIAMETER);
}

void player_camera_movement_update(struct player *p, v2f64 mouse_delta, b8 use_mouse)
{
    f64 zoom = 0.0;
    f64 sensitivity = 0.0;
    f64 SROL = {0}, CROL = {0}, SPCH = {0}, CPCH = {0}, SYAW = {0}, CYAW = {0};
    v3f64 eye_pos = {0};

    sensitivity = settings.mouse_sensitivity;
    eye_pos.x = p->state.transform.pos.x;
    eye_pos.y = p->state.transform.pos.y;
    eye_pos.z = p->state.transform.pos.z + p->eye_height;

    if (use_mouse)
    {
        if (p->state.flag & FLAG_PLAYER_ZOOMER)
            zoom = p->camera.zoom;

        if (p->camera_mode != PLAYER_CAMERA_MODE_STALKER)
            sensitivity = settings.mouse_sensitivity / (zoom / FSL_CAMERA_ZOOM_SENSITIVITY + 1.0); /* TODO: wtf is this shit? fix it or get rid of it */

        p->state.transform.rot.y += mouse_delta.y * sensitivity;
        p->state.transform.rot.z += mouse_delta.x * sensitivity;

        p->state.transform.rot.y = fsl_clamp_f64(p->state.transform.rot.y, -FSL_CAMERA_ANGLE_MAX, FSL_CAMERA_ANGLE_MAX);
        p->state.transform.rot.z = fmod(p->state.transform.rot.z, FSL_CAMERA_RANGE_MAX);
        if (p->state.transform.rot.z < 0.0)
            p->state.transform.rot.z += FSL_CAMERA_RANGE_MAX;
    }

    SROL = sin(p->state.transform.rot.x * FSL_DEG2RAD);
    CROL = cos(p->state.transform.rot.x * FSL_DEG2RAD);
    SPCH = sin(p->state.transform.rot.y * FSL_DEG2RAD);
    CPCH = cos(p->state.transform.rot.y * FSL_DEG2RAD);
    SYAW = sin(p->state.transform.rot.z * FSL_DEG2RAD);
    CYAW = cos(p->state.transform.rot.z * FSL_DEG2RAD);
    p->state.roll.sin = SYAW;
    p->state.roll.cos = CYAW;
    p->state.pitch.sin = SPCH;
    p->state.pitch.cos = CPCH;
    p->state.yaw.sin = SYAW;
    p->state.yaw.cos = CYAW;
    p->camera.roll.sin = SROL;
    p->camera.roll.cos = CROL;
    p->camera.pitch.sin = SPCH;
    p->camera.pitch.cos = CPCH;
    p->camera.yaw.sin = SYAW;
    p->camera.yaw.cos = CYAW;

    switch (p->camera_mode)
    {
        case PLAYER_CAMERA_MODE_1ST_PERSON:
            fsl_camera_movement_update(&p->camera,
                    p->state.transform.pos.x,
                    p->state.transform.pos.y,
                    p->state.transform.pos.z + p->eye_height,
                    p->state.transform.rot.x,
                    p->state.transform.rot.y,
                    p->state.transform.rot.z);
            break;

        case PLAYER_CAMERA_MODE_3RD_PERSON:
            fsl_camera_movement_update(&p->camera,
                    p->state.transform.pos.x - CYAW * CPCH * p->camera_distance,
                    p->state.transform.pos.y + SYAW * CPCH * p->camera_distance,
                    p->state.transform.pos.z + p->eye_height + SPCH * p->camera_distance,
                    p->state.transform.rot.x,
                    p->state.transform.rot.y,
                    p->state.transform.rot.z);
            break;

        case PLAYER_CAMERA_MODE_3RD_PERSON_FRONT:
            fsl_camera_movement_update(&p->camera,
                    p->state.transform.pos.x + CYAW * CPCH * p->camera_distance,
                    p->state.transform.pos.y - SYAW * CPCH * p->camera_distance,
                    p->state.transform.pos.z + p->eye_height - SPCH * p->camera_distance,
                    p->state.transform.rot.x,
                    -p->state.transform.rot.y,
                    p->state.transform.rot.z + FSL_CAMERA_RANGE_MAX / 2.0);
            break;

        case PLAYER_CAMERA_MODE_STALKER:
            fsl_camera_lookat_update(&p->camera,
                    p->camera.pos.x,
                    p->camera.pos.y,
                    p->camera.pos.z,
                    eye_pos.x,
                    eye_pos.y,
                    eye_pos.z);
            break;

            /* TODO: make the spectator camera mode */
        case PLAYER_CAMERA_MODE_SPECTATOR:
            break;

        default:
            break;
    }

    fsl_camera_movement_update(&p->camera_hud,
            0.0, 0.0, 0.0,
            p->camera.roll.angle,
            p->camera.pitch.angle,
            p->camera.yaw.angle);
}

void player_target_update(struct player *p)
{
    v3f64 origin = {0};
    v3f64 start = {0};
    v3f64 end = {0};

    origin.x = p->state.transform.pos.x;
    origin.y = p->state.transform.pos.y;
    origin.z = p->state.transform.pos.z;
    start.x = p->state.transform.pos.x;
    start.y = p->state.transform.pos.y;
    start.z = p->state.transform.pos.z + p->eye_height;
    end.x = start.x + p->state.yaw.cos * p->state.pitch.cos;
    end.y = start.y - p->state.yaw.sin * p->state.pitch.cos;
    end.z = start.z - p->state.pitch.sin;

    p->hit = block_hit_get(origin,
            start.x, start.y, start.z, end.x, end.y, end.z,
            settings.reach_distance);
}

u32 player_state_serialize(const void *world_info_struct)
{
    struct serialization_format_head head = {0};
    const struct world_info *world = (const struct world_info *)world_info_struct;
    struct player *player = world->player;
    str path[FSL_PATH_CAP] = {0};
    u64 file_len_pos = 0;
    u64 hash_pos = 0;
    u8 *data = NULL;
    u64 cursor = 0;
    u32 err_cache = 0;
    u32 i = 0;

    head.magic = PLAYER_STATE_MAGIC;
    head.version = PLAYER_STATE_VERSION;

    if (fsl_mem_alloc((void*)&data, sizeof(struct player_state) + sizeof(struct serialization_format_head),
                "player_state_serialize().data") != FSL_ERR_SUCCESS)
        return *GAME_ERR;

    snprintf(path, FSL_PATH_CAP, "%s"GAME_DIR_WORLD_NAME_PLAYERS"player_%.*s.bin",
            world->path, FSL_ID_CAP, player->state.name);

    head.mtime = fsl_time_raw_msec_get();
    cursor += fsl_write_be_u32(data + cursor, head.magic);
    cursor += fsl_write_be_u32(data + cursor, head.version);
    cursor += fsl_write_be_u64(data + cursor, head.mtime);
    file_len_pos = cursor;
    cursor += 8;
    hash_pos = cursor;
    cursor += 8;

    cursor += fsl_write_be_u64(data + cursor, player->state.time_world_enter);
    cursor += fsl_write_be_buf_u8(data + cursor, player->state.name, FSL_ID_CAP / sizeof(str));
    cursor += fsl_write_be_u64(data + cursor, player->state.flag);

    cursor += fsl_write_be_f64(data + cursor, player->state.transform.pos.x);
    cursor += fsl_write_be_f64(data + cursor, player->state.transform.pos.y);
    cursor += fsl_write_be_f64(data + cursor, player->state.transform.pos.z);
    cursor += fsl_write_be_f64(data + cursor, player->state.transform.rot.x);
    cursor += fsl_write_be_f64(data + cursor, player->state.transform.rot.y);
    cursor += fsl_write_be_f64(data + cursor, player->state.transform.rot.z);
    cursor += fsl_write_be_f64(data + cursor, player->state.transform.scale.x);
    cursor += fsl_write_be_f64(data + cursor, player->state.transform.scale.y);
    cursor += fsl_write_be_f64(data + cursor, player->state.transform.scale.z);
    cursor += fsl_write_be_f64(data + cursor, player->state.transform.pos_delta.x);
    cursor += fsl_write_be_f64(data + cursor, player->state.transform.pos_delta.y);
    cursor += fsl_write_be_f64(data + cursor, player->state.transform.pos_delta.z);
    cursor += fsl_write_be_f64(data + cursor, player->state.transform.rot_delta.x);
    cursor += fsl_write_be_f64(data + cursor, player->state.transform.rot_delta.y);
    cursor += fsl_write_be_f64(data + cursor, player->state.transform.rot_delta.z);
    cursor += fsl_write_be_f64(data + cursor, player->state.transform.scale_delta.x);
    cursor += fsl_write_be_f64(data + cursor, player->state.transform.scale_delta.y);
    cursor += fsl_write_be_f64(data + cursor, player->state.transform.scale_delta.z);

    cursor += fsl_write_be_f64(data + cursor, player->state.roll.angle);
    cursor += fsl_write_be_f64(data + cursor, player->state.pitch.angle);
    cursor += fsl_write_be_f64(data + cursor, player->state.yaw.angle);

    cursor += fsl_write_be_f64(data + cursor, player->state.kn.acceleration.x);
    cursor += fsl_write_be_f64(data + cursor, player->state.kn.acceleration.y);
    cursor += fsl_write_be_f64(data + cursor, player->state.kn.acceleration.z);
    cursor += fsl_write_be_f64(data + cursor, player->state.kn.velocity.x);
    cursor += fsl_write_be_f64(data + cursor, player->state.kn.velocity.y);
    cursor += fsl_write_be_f64(data + cursor, player->state.kn.velocity.z);
    cursor += fsl_write_be_f64(data + cursor, player->state.kn.speed);
    cursor += fsl_write_be_f64(data + cursor, player->state.kn.mass);
    cursor += fsl_write_be_f64(data + cursor, player->state.kn.mass_inv);

    cursor += fsl_write_be_f64(data + cursor, player->state.health);
    cursor += fsl_write_be_u32(data + cursor, player->state.camera_mode);

    cursor += fsl_write_be_i32(data + cursor, player->state.ch.x);
    cursor += fsl_write_be_i32(data + cursor, player->state.ch.y);
    cursor += fsl_write_be_i32(data + cursor, player->state.ch.z);
    cursor += fsl_write_be_i32(data + cursor, player->state.ch_delta.x);
    cursor += fsl_write_be_i32(data + cursor, player->state.ch_delta.y);
    cursor += fsl_write_be_i32(data + cursor, player->state.ch_delta.z);
    cursor += fsl_write_be_i64(data + cursor, player->state.spawn.x);
    cursor += fsl_write_be_i64(data + cursor, player->state.spawn.y);
    cursor += fsl_write_be_i64(data + cursor, player->state.spawn.z);

    for (i = 0; i < CONTAINER_HOTBAR_SLOTS_MAX; ++i)
    {
        cursor += fsl_write_be_u32(data + cursor, player->state.hotbar_slots[i].id);
        cursor += fsl_write_be_u32(data + cursor, player->state.hotbar_slots[i].count);
    }

    for (i = 0; i < CONTAINER_INVENTORY_SLOTS_MAX; ++i)
    {
        cursor += fsl_write_be_u32(data + cursor, player->state.inventory_slots[i].id);
        cursor += fsl_write_be_u32(data + cursor, player->state.inventory_slots[i].count);
    }

    cursor += fsl_write_be_f64(data + cursor, player->state.bbox.pos.x);
    cursor += fsl_write_be_f64(data + cursor, player->state.bbox.pos.y);
    cursor += fsl_write_be_f64(data + cursor, player->state.bbox.pos.z);
    cursor += fsl_write_be_f64(data + cursor, player->state.bbox.size.x);
    cursor += fsl_write_be_f64(data + cursor, player->state.bbox.size.y);
    cursor += fsl_write_be_f64(data + cursor, player->state.bbox.size.z);

    fsl_write_be_u64(data + file_len_pos, cursor);
    head.hash = fsl_hash_fnv1a_u64(data, HHC_FORMAT_HEAD_HASH_LEN);
    fsl_write_be_u64(data + hash_pos, head.hash);

    if (fsl_file_write(path, cursor, data, FALSE, FALSE) != FSL_ERR_SUCCESS)
        goto cleanup;

    LOGTRACE(FSL_FLAG_LOG_NO_VERBOSE,
            fsl_logger_stringf("Player State Serialized '%s'", path));

    fsl_mem_free((void*)&data, cursor, "player_state_serialize().data");
    *GAME_ERR = FSL_ERR_SUCCESS;
    return *GAME_ERR;

cleanup:

    err_cache = *GAME_ERR;
    fsl_mem_free((void*)&data, cursor, "player_state_serialize().data");
    *GAME_ERR = err_cache;
    return err_cache;
}

u32 player_state_deserialize(const void *world_info_struct)
{
    struct serialization_format_head head = {0};
    const struct world_info *world = (const struct world_info *)world_info_struct;
    struct player *player = world->player;
    str path[FSL_PATH_CAP] = {0};
    u8 *data = NULL;
    u64 cursor = 0;
    u64 len = 0;
    u32 err_cache = 0;
    u32 i = 0;

    snprintf(path, FSL_PATH_CAP, "%s"GAME_DIR_WORLD_NAME_PLAYERS"player_%.*s.bin",
            world->path, FSL_ID_CAP, player->state.name);

    len = fsl_file_contents_get(path, (void*)&data, FALSE);
    if (*GAME_ERR != FSL_ERR_SUCCESS || !data)
        return *GAME_ERR;

    cursor += fsl_read_be_buf_u32(data + cursor, &head.magic, 1);
    cursor += fsl_read_be_buf_u32(data + cursor, &head.version, 1);
    cursor += fsl_read_be_buf_u64(data + cursor, &head.mtime, 1);
    cursor += fsl_read_be_buf_u64(data + cursor, &head.file_len, 1);
    cursor += fsl_read_be_buf_u64(data + cursor, &head.hash, 1);

    if (head.magic != PLAYER_STATE_MAGIC)
    {
        LOGERROR(HHC_ERR_STATE_FORMAT_UNKNOWN,
                FSL_FLAG_LOG_NO_VERBOSE,
                fsl_logger_stringf("Failed to Deserialize Player State '%s', Format Unknown", player->state.name));
        goto cleanup;
    }

    if (head.version > PLAYER_STATE_VERSION)
    {
        LOGERROR(HHC_ERR_STATE_VERSION_UNKNOWN,
                FSL_FLAG_LOG_NO_VERBOSE,
                fsl_logger_stringf("Failed to Deserialize Player State '%s', Format Version Bigger than Current Supported Version", player->state.name));
        goto cleanup;
    }

    if (head.hash != fsl_hash_fnv1a_u64(data, HHC_FORMAT_HEAD_HASH_LEN))
    {
        LOGERROR(HHC_ERR_STATE_FORMAT_CORRUPT,
                FSL_FLAG_LOG_NO_VERBOSE,
                fsl_logger_stringf("Failed to Deserialize Player State '%s', Format Corrupted", player->state.name));
        goto cleanup;
    }

    switch (head.version)
    {
        case PLAYER_STATE_VERSION_1:
            cursor += fsl_read_be_buf_u64(data + cursor, &player->state.time_world_enter, 1);
            cursor += fsl_read_be_buf_u8(data + cursor, &player->state.name, FSL_ID_CAP / sizeof(str));
            cursor += fsl_read_be_buf_u64(data + cursor, &player->state.flag, 1);

            cursor += fsl_read_be_buf_f64(data + cursor, &player->state.transform.pos.x, 1);
            cursor += fsl_read_be_buf_f64(data + cursor, &player->state.transform.pos.y, 1);
            cursor += fsl_read_be_buf_f64(data + cursor, &player->state.transform.pos.z, 1);
            cursor += fsl_read_be_buf_f64(data + cursor, &player->state.transform.rot.x, 1);
            cursor += fsl_read_be_buf_f64(data + cursor, &player->state.transform.rot.y, 1);
            cursor += fsl_read_be_buf_f64(data + cursor, &player->state.transform.rot.z, 1);
            cursor += fsl_read_be_buf_f64(data + cursor, &player->state.transform.scale.x, 1);
            cursor += fsl_read_be_buf_f64(data + cursor, &player->state.transform.scale.y, 1);
            cursor += fsl_read_be_buf_f64(data + cursor, &player->state.transform.scale.z, 1);
            cursor += fsl_read_be_buf_f64(data + cursor, &player->state.transform.pos_delta.x, 1);
            cursor += fsl_read_be_buf_f64(data + cursor, &player->state.transform.pos_delta.y, 1);
            cursor += fsl_read_be_buf_f64(data + cursor, &player->state.transform.pos_delta.z, 1);
            cursor += fsl_read_be_buf_f64(data + cursor, &player->state.transform.rot_delta.x, 1);
            cursor += fsl_read_be_buf_f64(data + cursor, &player->state.transform.rot_delta.y, 1);
            cursor += fsl_read_be_buf_f64(data + cursor, &player->state.transform.rot_delta.z, 1);
            cursor += fsl_read_be_buf_f64(data + cursor, &player->state.transform.scale_delta.x, 1);
            cursor += fsl_read_be_buf_f64(data + cursor, &player->state.transform.scale_delta.y, 1);
            cursor += fsl_read_be_buf_f64(data + cursor, &player->state.transform.scale_delta.z, 1);

            cursor += fsl_read_be_buf_f64(data + cursor, &player->state.roll.angle, 1);
            cursor += fsl_read_be_buf_f64(data + cursor, &player->state.pitch.angle, 1);
            cursor += fsl_read_be_buf_f64(data + cursor, &player->state.yaw.angle, 1);

            cursor += fsl_read_be_buf_f64(data + cursor, &player->state.kn.acceleration.x, 1);
            cursor += fsl_read_be_buf_f64(data + cursor, &player->state.kn.acceleration.y, 1);
            cursor += fsl_read_be_buf_f64(data + cursor, &player->state.kn.acceleration.z, 1);
            cursor += fsl_read_be_buf_f64(data + cursor, &player->state.kn.velocity.x, 1);
            cursor += fsl_read_be_buf_f64(data + cursor, &player->state.kn.velocity.y, 1);
            cursor += fsl_read_be_buf_f64(data + cursor, &player->state.kn.velocity.z, 1);
            cursor += fsl_read_be_buf_f64(data + cursor, &player->state.kn.speed, 1);
            cursor += fsl_read_be_buf_f64(data + cursor, &player->state.kn.mass, 1);
            cursor += fsl_read_be_buf_f64(data + cursor, &player->state.kn.mass_inv, 1);

            cursor += fsl_read_be_buf_f64(data + cursor, &player->state.health, 1);
            cursor += fsl_read_be_buf_u32(data + cursor, &player->state.camera_mode, 1);

            cursor += fsl_read_be_buf_i32(data + cursor, &player->state.ch.x, 1);
            cursor += fsl_read_be_buf_i32(data + cursor, &player->state.ch.y, 1);
            cursor += fsl_read_be_buf_i32(data + cursor, &player->state.ch.z, 1);
            cursor += fsl_read_be_buf_i32(data + cursor, &player->state.ch_delta.x, 1);
            cursor += fsl_read_be_buf_i32(data + cursor, &player->state.ch_delta.y, 1);
            cursor += fsl_read_be_buf_i32(data + cursor, &player->state.ch_delta.z, 1);
            cursor += fsl_read_be_buf_i64(data + cursor, &player->state.spawn.x, 1);
            cursor += fsl_read_be_buf_i64(data + cursor, &player->state.spawn.y, 1);
            cursor += fsl_read_be_buf_i64(data + cursor, &player->state.spawn.z, 1);

            for (i = 0; i < CONTAINER_HOTBAR_SLOTS_MAX; ++i)
            {
                cursor += fsl_read_be_buf_u32(data + cursor, &player->state.hotbar_slots[i].id, 1);
                cursor += fsl_read_be_buf_u32(data + cursor, &player->state.hotbar_slots[i].count, 1);
            }

            for (i = 0; i < CONTAINER_INVENTORY_SLOTS_MAX; ++i)
            {
                cursor += fsl_read_be_buf_u32(data + cursor, &player->state.inventory_slots[i].id, 1);
                cursor += fsl_read_be_buf_u32(data + cursor, &player->state.inventory_slots[i].count, 1);
            }

            cursor += fsl_read_be_buf_f64(data + cursor, &player->state.bbox.pos.x, 1);
            cursor += fsl_read_be_buf_f64(data + cursor, &player->state.bbox.pos.y, 1);
            cursor += fsl_read_be_buf_f64(data + cursor, &player->state.bbox.pos.z, 1);
            cursor += fsl_read_be_buf_f64(data + cursor, &player->state.bbox.size.x, 1);
            cursor += fsl_read_be_buf_f64(data + cursor, &player->state.bbox.size.y, 1);
            cursor += fsl_read_be_buf_f64(data + cursor, &player->state.bbox.size.z, 1);
            break;

        default:
            LOGERROR(FSL_FLAG_LOG_NO_VERBOSE,
                    HHC_ERR_STATE_VERSION_UNKNOWN,
                    fsl_logger_stringf("Failed to Deserialize Player State '%s', Format Version Unknown", world->name));
            goto cleanup;
            break;
    }

    LOGTRACE(FSL_FLAG_LOG_NO_VERBOSE,
            fsl_logger_stringf("Player State Deserialized '%s"GAME_DIR_WORLD_NAME_PLAYERS"player_%.*s.bin'", world->path, FSL_ID_CAP, player->state.name));

    fsl_mem_free((void*)&data, len, "player_state_deserialize().data");

    *GAME_ERR = FSL_ERR_SUCCESS;
    return *GAME_ERR;

cleanup:

    err_cache = *GAME_ERR;
    fsl_mem_free((void*)&data, len, "player_state_deserialize().data");
    *GAME_ERR = err_cache;
    return *GAME_ERR;
}

void player_set_pos(struct player *p, f64 x, f64 y, f64 z)
{
    p->state.transform.pos.x = x;
    p->state.transform.pos.y = y;
    p->state.transform.pos.z = z;
    p->state.kn.velocity.x = 0.0;
    p->state.kn.velocity.y = 0.0;
    p->state.kn.velocity.z = 0.0;
    p->kn_forces[0].velocity.x = 0.0;
    p->kn_forces[0].velocity.y = 0.0;
    p->kn_forces[0].velocity.z = 0.0;
    p->kn_forces[1].velocity.x = 0.0;
    p->kn_forces[1].velocity.y = 0.0;
    p->kn_forces[1].velocity.z = 0.0;
}

void player_set_block(struct player *p, i64 x, i64 y, i64 z)
{
    p->state.transform.pos.x = (f64)x + 0.5;
    p->state.transform.pos.y = (f64)y + 0.5;
    p->state.transform.pos.z = (f64)z + 0.5;
}

void player_set_spawn(struct player *p, i64 x, i64 y, i64 z)
{
    p->state.spawn.x = x;
    p->state.spawn.y = y;
    p->state.spawn.z = z;
}

void player_spawn(struct player *p, b8 hard)
{
    player_set_pos(p,
            p->state.spawn.x + 0.5,
            p->state.spawn.y + 0.5,
            p->state.spawn.z + 0.5);

    if (hard)
    {
        p->state.health = 100.0;
        p->state.flag &= ~(FLAG_PLAYER_FLYING | FLAG_PLAYER_HUNGRY | FLAG_PLAYER_DEAD);
    }
}

void player_toggle_flying(struct player *p)
{
    p->state.flag ^= FLAG_PLAYER_FLYING;

    if (p->state.flag & FLAG_PLAYER_CINEMATIC_MOTION)
    {
        if (p->state.flag & FLAG_PLAYER_FLYING)
        {
            p->state.transform.pos.z += PLAYER_EYE_HEIGHT - p->size.x / 2.0;
            p->size.z = p->size.x;
            p->eye_height = p->size.x / 2.0f;
        }
        else
        {
            p->state.transform.pos.z -= PLAYER_EYE_HEIGHT - p->size.x / 2.0;
            p->size.z = 1.8f;
            p->eye_height = PLAYER_EYE_HEIGHT;
        }
        p->state.transform.scale.z = p->size.z / 1.8;
    }
}

void player_toggle_cinematic_motion(struct player *p)
{
    p->state.flag ^= FLAG_PLAYER_CINEMATIC_MOTION;

    if (p->state.flag & FLAG_PLAYER_CINEMATIC_MOTION)
        LOGDEBUG(FSL_FLAG_LOG_NO_VERBOSE | FSL_FLAG_LOG_CMD,
                "Cinematic Motion Toggled On");
    else
        LOGDEBUG(FSL_FLAG_LOG_NO_VERBOSE | FSL_FLAG_LOG_CMD,
                "Cinematic Motion Toggled Off");

    if (p->state.flag & FLAG_PLAYER_FLYING)
    {
        if (p->state.flag & FLAG_PLAYER_CINEMATIC_MOTION)
        {
            p->state.transform.pos.z += PLAYER_EYE_HEIGHT - p->size.x / 2.0;
            p->size.z = p->size.x;
            p->eye_height = p->size.x / 2.0f;
        }
        else
        {
            p->state.transform.pos.z -= PLAYER_EYE_HEIGHT - p->size.x / 2.0;
            p->size.z = 1.8f;
            p->eye_height = PLAYER_EYE_HEIGHT;
        }
        p->state.transform.scale.z = p->size.z / 1.8;
    }
}

void player_kill(struct player *p)
{
    p->state.health = 0.0;
    p->state.flag |= FLAG_PLAYER_DEAD;
    p->state.flag &= ~FLAG_PLAYER_CAN_JUMP;

    if (p->state.flag & FLAG_PLAYER_FLYING)
        player_toggle_cinematic_motion(p);

    if (p->state.flag & FLAG_PLAYER_CINEMATIC_MOTION)
        player_toggle_cinematic_motion(p);

    player_spawn(p, TRUE);

    LOGINFO(FSL_FLAG_LOG_NO_VERBOSE | FSL_FLAG_LOG_CMD,
            fsl_logger_stringf("%s %s", p->state.name, get_death_str(p)));
}

str *get_death_str(struct player *p)
{
    u64 index = fsl_rand_u32(fsl_time_raw_msec_get());
    index %= DEATH_STRINGS_MAX[p->death];

    switch (p->death)
    {
        case PLAYER_DEATH_REASON_COLLISION_WALL:
            return str_death_collision_wall[index];
            break;

        case PLAYER_DEATH_REASON_COLLISION_FLOOR:
            return str_death_collision_floor[index];
            break;

        case PLAYER_DEATH_REASON_COLLISION_CEILING:
            return str_death_collision_ceiling[index];
            break;

        default:
            break;
    }

    return NULL;
}
