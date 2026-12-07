#pragma once

#include <memory>
#include <glib-object.h>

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

template<typename T>
using GObjectPtr = std::unique_ptr<T, GObjectUnref>;