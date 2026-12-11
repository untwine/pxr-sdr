//
// Copyright 2025 Pixar
//
// Licensed under the terms set forth in the LICENSE.txt file available at
// https://openusd.org/license.
//

#include <pxr/sdr/pxr.h>
#include <pxr/tf/declarePtrs.h>
#include <pxr/tf/makePyConstructor.h>
#include <pxr/tf/pyContainerConversions.h>
#include <pxr/tf/pyFunction.h>
#include <pxr/tf/pyResultConversions.h>
#include <pxr/tf/pyPtrHelpers.h>
#include <pxr/sdr/declare.h>
#include <pxr/sdr/discoveryPlugin.h>
#include <pxr/sdr/filesystemDiscovery.h>

#include <pxr/boost/python.hpp>

SDR_NAMESPACE_USING_DIRECTIVE

using namespace pxr_boost::python;
using namespace TfPyContainerConversions;

namespace {

static _SdrFilesystemDiscoveryPluginRefPtr New()
{
    return TfCreateRefPtr(
        new _SdrFilesystemDiscoveryPlugin()
    );
}

static
_SdrFilesystemDiscoveryPluginRefPtr
NewWithFilter(_SdrFilesystemDiscoveryPlugin::Filter filter)
{
    return TfCreateRefPtr(
        new _SdrFilesystemDiscoveryPlugin(std::move(filter))
    );
}

// This is testing discovery from Python.  We need a discovery context
// but Python can't normally create one.  We implement a dummy context
// for just that purpose.
class _SdrContext : public SdrDiscoveryPluginContext {
public:
    ~_SdrContext() override = default;

    TfToken GetShadingSystem(const TfToken& discoveryType) const override
    {
        return discoveryType;
    }

    static TfRefPtr<_SdrContext> New()
    {
        return TfCreateRefPtr(new _SdrContext);
    }
};

void wrapFilesystemDiscoveryContext()
{
    typedef _SdrContext This;
    typedef TfWeakPtr<_SdrContext> ThisPtr;

    class_<This, ThisPtr, bases<SdrDiscoveryPluginContext>, noncopyable>(
        "Context", no_init)
        .def(TfPyRefAndWeakPtr())
        .def(TfMakePyConstructor(This::New))
        ;
}

}

void wrapFilesystemDiscovery()
{
    typedef _SdrFilesystemDiscoveryPlugin This;
    typedef _SdrFilesystemDiscoveryPluginPtr ThisPtr;

    return_value_policy<copy_const_reference> copyRefPolicy;
    from_python_sequence<std::vector<ThisPtr>, variable_capacity_policy>();

    TfPyFunctionFromPython<bool(SdrShaderNodeDiscoveryResult&)>();

    scope s =
    class_<This, ThisPtr, bases<SdrDiscoveryPlugin>, noncopyable>(
        "_FilesystemDiscoveryPlugin", no_init)
        .def(TfPyRefAndWeakPtr())
        .def(TfMakePyConstructor(New))
        .def(TfMakePyConstructor(NewWithFilter))
        .def("DiscoverShaderNodes", &This::DiscoverShaderNodes,
            return_value_policy<TfPySequenceToList>())
        .def("GetSearchURIs", &This::GetSearchURIs, copyRefPolicy)
        ;

    wrapFilesystemDiscoveryContext();
}
