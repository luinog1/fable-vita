#include "fch_character.h"

#include <math.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define FCH_VERSION 1U
#define FCH_MAX_BONES 255U
#define FCH_MAX_PRIMITIVES 32U
#define FCH_MAX_ANIMATIONS 32U
#define FCH_MAX_VERTICES 100000U
#define FCH_MAX_INDICES 300000U
#define FCH_MAX_TEXTURE_DIMENSION 1024U
#define FCH_MAX_FILE_BYTES (32U * 1024U * 1024U)
#define FCH_OFFSET(bytes) ((const void *)(uintptr_t)(bytes))

typedef struct {
    GLfloat position[3];
    GLfloat uv[2];
    uint8_t joints[4];
    uint8_t weights[4];
} FchVertex;

typedef struct {
    GLfloat position[3];
    GLfloat rotation[4];
} FchPose;

typedef struct {
    int32_t parent;
    char name[80];
    GLfloat bind_position[3];
    GLfloat bind_rotation[4];
    GLfloat inverse_bind[16];
} FchBone;

typedef struct {
    char name[80];
    uint32_t cyclic;
    GLfloat fps;
    uint32_t frame_count;
    GLfloat movement[3];
    FchPose *poses;
} FchAnimation;

typedef struct {
    uint32_t vertex_count;
    uint32_t index_count;
    uint32_t alpha_mode;
    FchVertex *vertices;
    FchVertex *skinned;
    uint16_t *indices;
    GLuint texture;
    GLuint vertex_buffer;
    GLuint index_buffer;
} FchPrimitive;

typedef struct {
    uint32_t bone_count;
    uint32_t primitive_count;
    uint32_t animation_count;
    FchBone *bones;
    FchPrimitive *primitives;
    FchAnimation *animations;
    GLfloat bounds_min[3];
    GLfloat bounds_max[3];
    GLfloat *global_matrices;
    GLfloat *skin_matrices;
    FchPose *sampled_pose;
} FchImpl;

static void fch_log(const char *path, const char *message)
{
    FILE *file;
    if (path == NULL) return;
    file = fopen(path, "a");
    if (file == NULL) return;
    fprintf(file, "%s\n", message);
    fclose(file);
}

static int read_bytes(FILE *file, void *target, size_t count)
{
    return fread(target, 1U, count, file) == count ? 0 : -1;
}

static int read_u16(FILE *file, uint16_t *value)
{
    return read_bytes(file, value, sizeof(*value));
}

static int read_u32(FILE *file, uint32_t *value)
{
    return read_bytes(file, value, sizeof(*value));
}

static int read_i32(FILE *file, int32_t *value)
{
    return read_bytes(file, value, sizeof(*value));
}

static int read_f32(FILE *file, GLfloat *value)
{
    return read_bytes(file, value, sizeof(*value));
}

static int read_floats(FILE *file, GLfloat *values, size_t count)
{
    return read_bytes(file, values, count * sizeof(GLfloat));
}

static void matrix_multiply(const GLfloat a[16], const GLfloat b[16], GLfloat out[16])
{
    GLfloat result[16];
    unsigned int row, column, k;
    for (row = 0U; row < 4U; ++row) {
        for (column = 0U; column < 4U; ++column) {
            GLfloat value = 0.0f;
            for (k = 0U; k < 4U; ++k)
                value += a[row * 4U + k] * b[k * 4U + column];
            result[row * 4U + column] = value;
        }
    }
    memcpy(out, result, sizeof(result));
}

static void pose_matrix(const GLfloat p[3], const GLfloat q[4], GLfloat m[16])
{
    GLfloat x=q[0], y=q[1], z=q[2], w=q[3];
    GLfloat n=sqrtf(x*x+y*y+z*z+w*w);
    if (n < 0.00001f) { x=0.0f; y=0.0f; z=0.0f; w=1.0f; }
    else { x/=n; y/=n; z/=n; w/=n; }

    m[0]=1.0f-2.0f*(y*y+z*z); m[1]=2.0f*(x*y-z*w); m[2]=2.0f*(x*z+y*w); m[3]=p[0];
    m[4]=2.0f*(x*y+z*w); m[5]=1.0f-2.0f*(x*x+z*z); m[6]=2.0f*(y*z-x*w); m[7]=p[1];
    m[8]=2.0f*(x*z-y*w); m[9]=2.0f*(y*z+x*w); m[10]=1.0f-2.0f*(x*x+y*y); m[11]=p[2];
    m[12]=0.0f; m[13]=0.0f; m[14]=0.0f; m[15]=1.0f;
}

static void quat_nlerp(const GLfloat a[4], const GLfloat b[4], GLfloat t, GLfloat out[4])
{
    GLfloat dot=a[0]*b[0]+a[1]*b[1]+a[2]*b[2]+a[3]*b[3];
    GLfloat sign=(dot < 0.0f) ? -1.0f : 1.0f;
    GLfloat n;
    unsigned int i;
    for (i=0U; i<4U; ++i) out[i]=a[i]+(b[i]*sign-a[i])*t;
    n=sqrtf(out[0]*out[0]+out[1]*out[1]+out[2]*out[2]+out[3]*out[3]);
    if (n < 0.00001f) { out[0]=0.0f; out[1]=0.0f; out[2]=0.0f; out[3]=1.0f; }
    else for (i=0U; i<4U; ++i) out[i]/=n;
}

static void impl_free(FchImpl *impl)
{
    uint32_t i;
    if (impl == NULL) return;
    if (impl->primitives != NULL) {
        for (i=0U; i<impl->primitive_count; ++i) {
            FchPrimitive *p=&impl->primitives[i];
            if (p->texture) glDeleteTextures(1,&p->texture);
            if (p->vertex_buffer) glDeleteBuffers(1,&p->vertex_buffer);
            if (p->index_buffer) glDeleteBuffers(1,&p->index_buffer);
            free(p->vertices); free(p->skinned); free(p->indices);
        }
    }
    if (impl->animations != NULL) {
        for (i=0U; i<impl->animation_count; ++i) free(impl->animations[i].poses);
    }
    free(impl->bones); free(impl->primitives); free(impl->animations);
    free(impl->global_matrices); free(impl->skin_matrices); free(impl->sampled_pose);
    free(impl);
}

void fch_character_destroy(FchCharacter *character)
{
    if (character == NULL) return;
    impl_free((FchImpl *)character->implementation);
    memset(character,0,sizeof(*character));
}

int fch_character_load(FchCharacter *character, const char *path, const char *log_path)
{
    FILE *file=NULL;
    FchImpl *impl=NULL;
    char magic[4];
    uint32_t version, flags, reserved, i, j;
    long file_size;
    char message[192];

    if (character == NULL || path == NULL) return -1;
    memset(character,0,sizeof(*character));
    file=fopen(path,"rb");
    if (file == NULL) {
        snprintf(message,sizeof(message),"FCH loader: cannot open %s",path);
        fch_log(log_path,message);
        return -1;
    }
    if (fseek(file,0,SEEK_END)!=0 || (file_size=ftell(file))<52L ||
        (unsigned long)file_size>FCH_MAX_FILE_BYTES || fseek(file,0,SEEK_SET)!=0) {
        fch_log(log_path,"FCH loader: invalid file size.");
        goto fail;
    }

    impl=(FchImpl *)calloc(1U,sizeof(FchImpl));
    if (impl==NULL) goto fail;

    if (read_bytes(file,magic,4U)!=0 || read_u32(file,&version)!=0 ||
        read_u32(file,&impl->bone_count)!=0 || read_u32(file,&impl->primitive_count)!=0 ||
        read_u32(file,&impl->animation_count)!=0 || read_u32(file,&flags)!=0 ||
        read_u32(file,&reserved)!=0 || read_floats(file,impl->bounds_min,3U)!=0 ||
        read_floats(file,impl->bounds_max,3U)!=0) {
        fch_log(log_path,"FCH loader: truncated package header.");
        goto fail;
    }
    (void)flags;
    (void)reserved;
    if (memcmp(magic,"FCH1",4U)!=0 || version!=FCH_VERSION ||
        impl->bone_count==0U || impl->bone_count>FCH_MAX_BONES ||
        impl->primitive_count==0U || impl->primitive_count>FCH_MAX_PRIMITIVES ||
        impl->animation_count==0U || impl->animation_count>FCH_MAX_ANIMATIONS) {
        fch_log(log_path,"FCH loader: unsupported version or counts.");
        goto fail;
    }
    for (i=0U;i<3U;++i) {
        if (!isfinite(impl->bounds_min[i]) || !isfinite(impl->bounds_max[i]) ||
            impl->bounds_min[i]>impl->bounds_max[i]) {
            fch_log(log_path,"FCH loader: invalid bounds.");
            goto fail;
        }
    }

    impl->bones=(FchBone *)calloc(impl->bone_count,sizeof(FchBone));
    impl->primitives=(FchPrimitive *)calloc(impl->primitive_count,sizeof(FchPrimitive));
    impl->animations=(FchAnimation *)calloc(impl->animation_count,sizeof(FchAnimation));
    impl->global_matrices=(GLfloat *)calloc((size_t)impl->bone_count*16U,sizeof(GLfloat));
    impl->skin_matrices=(GLfloat *)calloc((size_t)impl->bone_count*16U,sizeof(GLfloat));
    impl->sampled_pose=(FchPose *)calloc(impl->bone_count,sizeof(FchPose));
    if (!impl->bones || !impl->primitives || !impl->animations ||
        !impl->global_matrices || !impl->skin_matrices || !impl->sampled_pose) {
        fch_log(log_path,"FCH loader: out of memory for model tables.");
        goto fail;
    }

    for (i=0U;i<impl->bone_count;++i) {
        FchBone *b=&impl->bones[i];
        uint16_t name_length;
        if (read_i32(file,&b->parent)!=0 || read_u16(file,&name_length)!=0 ||
            name_length==0U || name_length>=sizeof(b->name) ||
            read_floats(file,b->bind_position,3U)!=0 ||
            read_floats(file,b->bind_rotation,4U)!=0 ||
            read_floats(file,b->inverse_bind,16U)!=0 ||
            read_bytes(file,b->name,name_length)!=0) {
            fch_log(log_path,"FCH loader: malformed bone table.");
            goto fail;
        }
        b->name[name_length]='\0';
        if (b->parent < -1 || b->parent >= (int32_t)impl->bone_count ||
            b->parent == (int32_t)i || b->parent >= (int32_t)i) {
            fch_log(log_path,"FCH loader: invalid/non-topological bone parent.");
            goto fail;
        }
    }

    for (i=0U;i<impl->primitive_count;++i) {
        FchPrimitive *p=&impl->primitives[i];
        uint32_t width,height,texture_id,unused;
        uint64_t pixel_bytes;
        unsigned char *pixels;
        GLenum gl_error;

        if (read_u32(file,&p->vertex_count)!=0 || read_u32(file,&p->index_count)!=0 ||
            read_u32(file,&width)!=0 || read_u32(file,&height)!=0 ||
            read_u32(file,&p->alpha_mode)!=0 || read_u32(file,&texture_id)!=0 ||
            read_u32(file,&unused)!=0) {
            fch_log(log_path,"FCH loader: truncated primitive header.");
            goto fail;
        }
        (void)texture_id; (void)unused;
        if (p->vertex_count==0U || p->vertex_count>FCH_MAX_VERTICES ||
            p->index_count==0U || p->index_count>FCH_MAX_INDICES ||
            p->index_count%3U!=0U || width==0U || height==0U ||
            width>FCH_MAX_TEXTURE_DIMENSION || height>FCH_MAX_TEXTURE_DIMENSION ||
            p->alpha_mode>1U) {
            fch_log(log_path,"FCH loader: invalid primitive or texture dimensions.");
            goto fail;
        }
        pixel_bytes=(uint64_t)width*(uint64_t)height*4U;
        if (pixel_bytes>4U*1024U*1024U) goto fail;

        p->vertices=(FchVertex *)malloc((size_t)p->vertex_count*sizeof(FchVertex));
        p->skinned=(FchVertex *)malloc((size_t)p->vertex_count*sizeof(FchVertex));
        p->indices=(uint16_t *)malloc((size_t)p->index_count*sizeof(uint16_t));
        pixels=(unsigned char *)malloc((size_t)pixel_bytes);
        if (!p->vertices || !p->skinned || !p->indices || !pixels) {
            free(pixels);
            fch_log(log_path,"FCH loader: insufficient memory for primitive.");
            goto fail;
        }
        if (read_bytes(file,p->vertices,(size_t)p->vertex_count*sizeof(FchVertex))!=0 ||
            read_bytes(file,p->indices,(size_t)p->index_count*sizeof(uint16_t))!=0 ||
            read_bytes(file,pixels,(size_t)pixel_bytes)!=0) {
            free(pixels);
            fch_log(log_path,"FCH loader: truncated primitive payload.");
            goto fail;
        }
        for (j=0U;j<p->index_count;++j) {
            if ((uint32_t)p->indices[j]>=p->vertex_count) {
                free(pixels);
                fch_log(log_path,"FCH loader: index outside vertex array.");
                goto fail;
            }
        }

        glGenTextures(1,&p->texture);
        glBindTexture(GL_TEXTURE_2D,p->texture);
        glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_MIN_FILTER,GL_LINEAR);
        glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_MAG_FILTER,GL_LINEAR);
        glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_WRAP_S,GL_CLAMP_TO_EDGE);
        glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_WRAP_T,GL_CLAMP_TO_EDGE);
        glTexImage2D(GL_TEXTURE_2D,0,GL_RGBA,(GLsizei)width,(GLsizei)height,0,
                     GL_RGBA,GL_UNSIGNED_BYTE,pixels);
        glBindTexture(GL_TEXTURE_2D,0);
        free(pixels);
        gl_error=glGetError();
        if (p->texture==0U || gl_error!=GL_NO_ERROR) {
            snprintf(message,sizeof(message),"FCH loader: texture upload GL error 0x%04x.",
                     (unsigned int)gl_error);
            fch_log(log_path,message);
            goto fail;
        }

        glGenBuffers(1,&p->vertex_buffer);
        glGenBuffers(1,&p->index_buffer);
        if (p->vertex_buffer==0U || p->index_buffer==0U) {
            fch_log(log_path,"FCH loader: unable to allocate GPU buffers.");
            goto fail;
        }
        glBindBuffer(GL_ELEMENT_ARRAY_BUFFER,p->index_buffer);
        glBufferData(GL_ELEMENT_ARRAY_BUFFER,
                     (GLsizeiptr)((size_t)p->index_count*sizeof(uint16_t)),
                     p->indices,GL_STATIC_DRAW);
    }

    for (i=0U;i<impl->animation_count;++i) {
        FchAnimation *a=&impl->animations[i];
        uint16_t name_length, clip_flags;
        uint64_t pose_count;
        if (read_u16(file,&name_length)!=0 || read_u16(file,&clip_flags)!=0 ||
            read_f32(file,&a->fps)!=0 || read_u32(file,&a->frame_count)!=0 ||
            read_floats(file,a->movement,3U)!=0 || name_length==0U ||
            name_length>=sizeof(a->name) || a->fps<=0.0f ||
            a->frame_count==0U || a->frame_count>1000U ||
            read_bytes(file,a->name,name_length)!=0) {
            fch_log(log_path,"FCH loader: malformed animation header.");
            goto fail;
        }
        a->name[name_length]='\0';
        a->cyclic=(clip_flags&1U)!=0U;
        pose_count=(uint64_t)a->frame_count*impl->bone_count;
        if (pose_count>1000000U) goto fail;
        a->poses=(FchPose *)malloc((size_t)pose_count*sizeof(FchPose));
        if (a->poses==NULL ||
            read_bytes(file,a->poses,(size_t)pose_count*sizeof(FchPose))!=0) {
            fch_log(log_path,"FCH loader: truncated animation pose array.");
            goto fail;
        }
    }

    if (fgetc(file)!=EOF) {
        fch_log(log_path,"FCH loader: unexpected trailing data.");
        goto fail;
    }
    fclose(file);
    character->implementation=impl;
    character->bone_count=impl->bone_count;
    character->primitive_count=impl->primitive_count;
    character->animation_count=impl->animation_count;
    memcpy(character->bounds_min,impl->bounds_min,sizeof(impl->bounds_min));
    memcpy(character->bounds_max,impl->bounds_max,sizeof(impl->bounds_max));
    snprintf(message,sizeof(message),"FCH loader: OK; bones=%lu primitives=%lu animations=%lu.",
             (unsigned long)impl->bone_count,(unsigned long)impl->primitive_count,
             (unsigned long)impl->animation_count);
    fch_log(log_path,message);
    return 0;

fail:
    if (file) fclose(file);
    impl_free(impl);
    memset(character,0,sizeof(*character));
    return -1;
}

int fch_character_find_animation(const FchCharacter *character, const char *name)
{
    FchImpl *impl;
    uint32_t i;
    if (!character || !character->implementation || !name) return -1;
    impl=(FchImpl *)character->implementation;
    for (i=0U;i<impl->animation_count;++i)
        if (strcmp(impl->animations[i].name,name)==0) return (int)i;
    return -1;
}

static int sample_animation(FchImpl *impl, int animation_index, GLfloat time)
{
    FchAnimation *a;
    GLfloat fp, fraction;
    uint32_t f0,f1,i;
    if (animation_index<0 || (uint32_t)animation_index>=impl->animation_count) return -1;
    a=&impl->animations[animation_index];
    fp=fmaxf(0.0f,time)*a->fps;
    if (a->cyclic) fp=fmodf(fp,(GLfloat)a->frame_count);
    else fp=fminf(fp,(GLfloat)(a->frame_count-1U));
    f0=(uint32_t)floorf(fp); f1=f0+1U;
    if (a->cyclic) f1%=a->frame_count;
    else if (f1>=a->frame_count) f1=a->frame_count-1U;
    fraction=fp-(GLfloat)f0;

    for (i=0U;i<impl->bone_count;++i) {
        const FchPose *p0=&a->poses[(size_t)f0*impl->bone_count+i];
        const FchPose *p1=&a->poses[(size_t)f1*impl->bone_count+i];
        FchPose *out=&impl->sampled_pose[i];
        unsigned int axis;
        for (axis=0U;axis<3U;++axis)
            out->position[axis]=p0->position[axis]+
                (p1->position[axis]-p0->position[axis])*fraction;
        quat_nlerp(p0->rotation,p1->rotation,fraction,out->rotation);
    }
    return 0;
}

static void update_skin(FchImpl *impl)
{
    uint32_t i;
    for (i=0U;i<impl->bone_count;++i) {
        GLfloat local[16];
        GLfloat *global=impl->global_matrices+(size_t)i*16U;
        GLfloat *skin=impl->skin_matrices+(size_t)i*16U;
        FchBone *bone=&impl->bones[i];
        pose_matrix(impl->sampled_pose[i].position,impl->sampled_pose[i].rotation,local);
        if (bone->parent>=0) {
            const GLfloat *parent=impl->global_matrices+(size_t)bone->parent*16U;
            matrix_multiply(parent,local,global);
        } else memcpy(global,local,sizeof(local));
        matrix_multiply(global,bone->inverse_bind,skin);
    }
}

static void skin_primitive(FchImpl *impl,FchPrimitive *p)
{
    uint32_t i;
    for (i=0U;i<p->vertex_count;++i) {
        const FchVertex *src=&p->vertices[i];
        FchVertex *dst=&p->skinned[i];
        GLfloat output[3]={0.0f,0.0f,0.0f};
        unsigned int k;
        unsigned int weight_sum=0U;
        for (k=0U;k<4U;++k) weight_sum+=src->weights[k];
        if (weight_sum==0U) {
            memcpy(dst,src,sizeof(*dst));
            continue;
        }
        for (k=0U;k<4U;++k) {
            const uint8_t joint=src->joints[k];
            const uint8_t wb=src->weights[k];
            const GLfloat w=(GLfloat)wb/(GLfloat)weight_sum;
            const GLfloat *m;
            GLfloat x,y,z;
            if (wb==0U || joint>=impl->bone_count) continue;
            m=impl->skin_matrices+(size_t)joint*16U;
            x=src->position[0]; y=src->position[1]; z=src->position[2];
            output[0]+=(m[0]*x+m[1]*y+m[2]*z+m[3])*w;
            output[1]+=(m[4]*x+m[5]*y+m[6]*z+m[7])*w;
            output[2]+=(m[8]*x+m[9]*y+m[10]*z+m[11])*w;
        }
        memcpy(dst->position,output,sizeof(output));
        memcpy(dst->uv,src->uv,sizeof(dst->uv));
        memcpy(dst->joints,src->joints,sizeof(dst->joints));
        memcpy(dst->weights,src->weights,sizeof(dst->weights));
    }
}

int fch_character_draw(FchCharacter *character,int animation_index,GLfloat animation_time,
                       GLfloat yaw_degrees,GLfloat model_scale)
{
    FchImpl *impl;
    uint32_t i;
    if (!character || !character->implementation) return -1;
    impl=(FchImpl *)character->implementation;
    if (sample_animation(impl,animation_index,animation_time)!=0) return -1;
    update_skin(impl);

    glPushMatrix();
    glRotatef(yaw_degrees,0.0f,1.0f,0.0f);
    /* Original Fable model data is Z-up; converted Oakvale scene is Y-up. */
    glRotatef(-90.0f,1.0f,0.0f,0.0f);
    glScalef(model_scale,model_scale,model_scale);
    glEnable(GL_TEXTURE_2D);
    glColor4f(1.0f,1.0f,1.0f,1.0f);
    glDisable(GL_BLEND);
    glDepthMask(GL_TRUE);

    for (i=0U;i<impl->primitive_count;++i) {
        FchPrimitive *p=&impl->primitives[i];
        skin_primitive(impl,p);
        glBindBuffer(GL_ARRAY_BUFFER,p->vertex_buffer);
        glBufferData(GL_ARRAY_BUFFER,
                     (GLsizeiptr)((size_t)p->vertex_count*sizeof(FchVertex)),
                     p->skinned,GL_DYNAMIC_DRAW);
        glBindBuffer(GL_ELEMENT_ARRAY_BUFFER,p->index_buffer);
        glBindTexture(GL_TEXTURE_2D,p->texture);
        if (p->alpha_mode) {
            glEnable(GL_ALPHA_TEST);
            glAlphaFunc(GL_GEQUAL,0.5f);
        } else glDisable(GL_ALPHA_TEST);
        glVertexPointer(3,GL_FLOAT,sizeof(FchVertex),FCH_OFFSET(offsetof(FchVertex,position)));
        glTexCoordPointer(2,GL_FLOAT,sizeof(FchVertex),FCH_OFFSET(offsetof(FchVertex,uv)));
        glDrawElements(GL_TRIANGLES,(GLsizei)p->index_count,GL_UNSIGNED_SHORT,FCH_OFFSET(0));
    }
    glDisable(GL_ALPHA_TEST);
    glDepthMask(GL_TRUE);
    glPopMatrix();
    return 0;
}

GLfloat fch_character_height(const FchCharacter *character)
{
    return character ? character->bounds_max[2]-character->bounds_min[2] : 0.0f;
}
