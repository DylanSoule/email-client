#pragma once

#include <memory>
#include <glib-object.h>

/*
Unique pointer that releases its GObject with g_object_unref when destroyed.
*/
struct GObjectUnref
{
    template<typename T>
    void operator()(T* ptr) const noexcept
    {
        if (ptr)
        {
            g_object_unref(ptr);
        }
    }
};

/*
Owns a GObject-derived pointer and applies GObjectUnref when it is reset or destroyed.
*/
template<typename T>
using GObjectPtr = std::unique_ptr<T, GObjectUnref>;