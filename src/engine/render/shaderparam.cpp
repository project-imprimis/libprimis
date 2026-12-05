// texture.cpp: texture slot management

#include "../libprimis-headers/cube.h"
#include "../../shared/geomexts.h"
#include "../../shared/glexts.h"
#include "../../shared/stream.h"

#include "imagedata.h"
#include "octarender.h"
#include "renderwindow.h"
#include "shaderparam.h"
#include "shader.h"
#include "texture.h"

#include "world/light.h"
#include "world/material.h"
#include "world/octaedit.h"
#include "world/octaworld.h"
#include "world/world.h"

#include "interface/console.h"
#include "interface/control.h"

//globalshaderparam

GlobalShaderParam::GlobalShaderParam(const char *initname) : name(initname), param(nullptr) {}

GlobalShaderParamState &GlobalShaderParam::getglobalparam(const std::string &paramname) const
{
    std::map<std::string, GlobalShaderParamState>::iterator itr = globalparams.find(paramname);
    if(itr != globalparams.end())
    {
        return (*itr).second;
    }
    else
    {
        GlobalShaderParamState &gparam = globalparams[paramname];
        gparam.buf.fill(-1);
        gparam.version = -1;
        return gparam;
    }
}

GlobalShaderParamState &GlobalShaderParam::resolve()
{
    if(!param)
    {
        param = &getglobalparam(name);
    }
    param->changed();
    return *param;
}

void GlobalShaderParam::setf(float x, float y, float z, float w)
{
    GlobalShaderParamState &g = resolve();
    g.fval[0] = x;
    g.fval[1] = y;
    g.fval[2] = z;
    g.fval[3] = w;
}

void GlobalShaderParam::set(const vec &v, float w)
{
    setf(v.x, v.y, v.z, w);
}

void GlobalShaderParam::set(const vec2 &v, float z, float w)
{
    setf(v.x, v.y, z, w);
}

void GlobalShaderParam::set(const matrix3 &m)
{
    std::memcpy(resolve().fval.data(), m.a.data(), sizeof(m));
}

void GlobalShaderParam::set(const matrix4 &m)
{
    std::memcpy(resolve().fval.data(), m.a.data(), sizeof(m));
}

std::map<std::string, GlobalShaderParamState> globalparams;

//ShaderParamBinding

ShaderParamBinding::ShaderParamBinding(GLint initloc, GLsizei initsize, GLenum initformat) :
    loc(initloc), size(initsize), format(initformat)
{
}

//localshaderparamstate

LocalShaderParamState::LocalShaderParamState(GLint initloc, GLsizei initsize, GLenum initformat) :
    ShaderParamBinding(initloc, initsize, initformat)
{
}

// globalshaderparamuse

GlobalShaderParamUse::GlobalShaderParamUse(GLint initloc, GLsizei initsize, GLenum initformat, const GlobalShaderParamState *initparam, int initversion) :
    ShaderParamBinding(initloc, initsize, initformat),  param(initparam), version(initversion)
    {
    }

void GlobalShaderParamUse::flush()
{
    if(version == param->version)
    {
        return;
    }
    switch(format)
    {
        case GL_BOOL:
        case GL_FLOAT:
        {
            glUniform1fv(loc, size, param->fval.data());
            break;
        }
        case GL_BOOL_VEC2:
        case GL_FLOAT_VEC2:
        {
            glUniform2fv(loc, size, param->fval.data());
            break;
        }
        case GL_BOOL_VEC3:
        case GL_FLOAT_VEC3:
        {
            glUniform3fv(loc, size, param->fval.data());
            break;
        }
        case GL_BOOL_VEC4:
        case GL_FLOAT_VEC4:
        {
            glUniform4fv(loc, size, param->fval.data());
            break;
        }
        case GL_INT:
        {
            glUniform1iv(loc, size, param->ival.data());
            break;
        }
        case GL_INT_VEC2:
        {
            glUniform2iv(loc, size, param->ival.data());
            break;
        }
        case GL_INT_VEC3:
        {
            glUniform3iv(loc, size, param->ival.data());
            break;
        }
        case GL_INT_VEC4:
        {
            glUniform4iv(loc, size, param->ival.data());
            break;
        }
        case GL_UNSIGNED_INT:
        {
            glUniform1uiv(loc, size, param->uval.data());
            break;
        }
        case GL_UNSIGNED_INT_VEC2:
        {
            glUniform2uiv(loc, size, param->uval.data());
            break;
        }
        case GL_UNSIGNED_INT_VEC3:
        {
            glUniform3uiv(loc, size, param->uval.data());
            break;
        }
        case GL_UNSIGNED_INT_VEC4:
        {
            glUniform4uiv(loc, size, param->uval.data());
            break;
        }
        case GL_FLOAT_MAT2:
        {
            glUniformMatrix2fv(loc, 1, GL_FALSE, param->fval.data());
            break;
        }
        case GL_FLOAT_MAT3:
        {
            glUniformMatrix3fv(loc, 1, GL_FALSE, param->fval.data());
            break;
        }
        case GL_FLOAT_MAT4:
        {
            glUniformMatrix4fv(loc, 1, GL_FALSE, param->fval.data());
            break;
        }
    }
    version = param->version;
}

//localshaderparam

LocalShaderParam::LocalShaderParam(const char *newname) : name(newname), loc(-1)
{
}

const LocalShaderParamState *LocalShaderParam::resolve() const
{
    const Shader *s = Shader::lastshader;
    if(!s)
    {
        return nullptr;
    }
    if(!(s->localparamremap.size() > static_cast<uint>(loc)))
    {
        if(loc == -1)
        {
            loc = getlocalparam(name);
        }
        if(!(s->localparamremap.size() > static_cast<uint>(loc)))
        {
            return nullptr;
        }
    }
    uchar remap = s->localparamremap[loc];
    return (s->localparams.size() > remap) ? &s->localparams[remap] : nullptr;
}

void LocalShaderParam::setf(float x, float y, float z, float w) const
{
    const ShaderParamBinding *b = resolve();
    if(b)
    {
        switch(b->format)
        {
            case GL_BOOL:
            case GL_FLOAT:
            {
                glUniform1f(b->loc, x);
                break;
            }
            case GL_BOOL_VEC2:
            case GL_FLOAT_VEC2:
            {
                glUniform2f(b->loc, x, y);
                break;
            }
            case GL_BOOL_VEC3:
            case GL_FLOAT_VEC3:
            {
                glUniform3f(b->loc, x, y, z);
                break;
            }
            case GL_BOOL_VEC4:
            case GL_FLOAT_VEC4:
            {
                glUniform4f(b->loc, x, y, z, w);
                break;
            }
            case GL_INT:
            {
                glUniform1i(b->loc, static_cast<int>(x));
                break;
            }
            case GL_INT_VEC2:
            {
                glUniform2i(b->loc, static_cast<int>(x), static_cast<int>(y));
                break;
            }
            case GL_INT_VEC3:
            {
                glUniform3i(b->loc, static_cast<int>(x), static_cast<int>(y), static_cast<int>(z));
                break;
            }
            case GL_INT_VEC4:
            {
                glUniform4i(b->loc, static_cast<int>(x), static_cast<int>(y), static_cast<int>(z), static_cast<int>(w));
                break;
            }
            case GL_UNSIGNED_INT:
            {
                glUniform1ui(b->loc, static_cast<uint>(x));
                break;
            }
            case GL_UNSIGNED_INT_VEC2:
            {
                glUniform2ui(b->loc, static_cast<uint>(x), static_cast<uint>(y));
                break;
            }
            case GL_UNSIGNED_INT_VEC3:
            {
                glUniform3ui(b->loc, static_cast<uint>(x), static_cast<uint>(y), static_cast<uint>(z));
                break;
            }
            case GL_UNSIGNED_INT_VEC4:
            {
                glUniform4ui(b->loc, static_cast<uint>(x), static_cast<uint>(y), static_cast<uint>(z), static_cast<uint>(w));
                break;
            }
        }
    }
}

void LocalShaderParam::set(const vec &v, float w) const
{
    setf(v.x, v.y, v.z, w);
}

void LocalShaderParam::set(const vec4<float> &v) const
{
    setf(v.x, v.y, v.z, v.w);
}

void LocalShaderParam::setv(const float *f, int n) const
{
    const ShaderParamBinding *b = resolve();
    if(b)
    {
        glUniform1fv(b->loc, n, f);
    }
}

void LocalShaderParam::setv(const vec *v, int n) const
{
    const ShaderParamBinding *b = resolve();
    if(b)
    {
        glUniform3fv(b->loc, n, v->data());
    }
}

void LocalShaderParam::setv(const vec2 *v, int n) const
{
    const ShaderParamBinding *b = resolve();
    if(b)
    {
        glUniform2fv(b->loc, n, v->data());
    }
}

void LocalShaderParam::setv(const vec4<float> *v, int n) const
{
    const ShaderParamBinding *b = resolve();
    if(b)
    {
        glUniform4fv(b->loc, n, v->data());
    }
}

void LocalShaderParam::setv(const matrix3 *m, int n) const
{
    const ShaderParamBinding *b = resolve();
    if(b)
    {
        glUniformMatrix3fv(b->loc, n, GL_FALSE, m->a.data());
    }
}

void LocalShaderParam::setv(const matrix4 *m, int n) const
{
    const ShaderParamBinding *b = resolve();
    if(b)
    {
        glUniformMatrix4fv(b->loc, n, GL_FALSE, m->a.data());
    }
}

void LocalShaderParam::set(const matrix3 &m) const
{
    setv(&m);
}

void LocalShaderParam::set(const matrix4 &m) const
{
    setv(&m);
}
