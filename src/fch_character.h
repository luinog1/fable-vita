#ifndef FCH_CHARACTER_H
#define FCH_CHARACTER_H

#include <vitaGL.h>
#include <stdint.h>

typedef struct {
    void *implementation;
    uint32_t bone_count;
    uint32_t primitive_count;
    uint32_t animation_count;
    GLfloat bounds_min[3];
    GLfloat bounds_max[3];
} FchCharacter;

int fch_character_load(FchCharacter *character, const char *path, const char *log_path);
int fch_character_find_animation(const FchCharacter *character, const char *name);
int fch_character_draw(FchCharacter *character, int animation_index, GLfloat animation_time,
                       GLfloat yaw_degrees, GLfloat model_scale);
GLfloat fch_character_height(const FchCharacter *character);
void fch_character_destroy(FchCharacter *character);

#endif
