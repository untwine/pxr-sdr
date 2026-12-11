//
// Copyright 2025 Pixar
//
// Licensed under the terms set forth in the LICENSE.txt file available at
// https://openusd.org/license.
//

#include <pxr/sdr/pxr.h>
#include <pxr/sdr/filesystemDiscoveryHelpers.h>
#include <pxr/tf/pyResultConversions.h>
#include <pxr/tf/weakPtr.h>

#include <pxr/boost/python.hpp>
#include <pxr/boost/python/def.hpp>
#include <pxr/boost/python/tuple.hpp>

SDR_NAMESPACE_USING_DIRECTIVE

using namespace pxr_boost::python;

static SdrShaderNodeDiscoveryResultVec
_WrapFsHelpersDiscoverShaderNodes(
    const SdrStringVec& searchPaths,
    const SdrStringVec& allowedExtensions,
    bool followSymlinks,
    const TfWeakPtr<SdrDiscoveryPluginContext>& context)
{
    return SdrFsHelpersDiscoverShaderNodes(searchPaths,
                                           allowedExtensions,
                                           followSymlinks,
                                           get_pointer(context));
}

static object
_WrapFsHelpersSplitShaderIdentifier(const TfToken &identifier)
{
    TfToken function, name;
    SdrVersion version;
    if (SdrFsHelpersSplitShaderIdentifier(identifier,
            &function, &name, &version)) {
        return pxr_boost::python::make_tuple(function, name, version);
    } else {
        return object();
    }
}

void wrapFilesystemDiscoveryHelpers()
{
    class_<SdrDiscoveryUri>("DiscoveryUri")
        .def(init<SdrDiscoveryUri>())
        .def_readwrite("uri", &SdrDiscoveryUri::uri)
        .def_readwrite("resolvedUri", &SdrDiscoveryUri::resolvedUri)
    ;

    def("FsHelpersSplitShaderIdentifier", _WrapFsHelpersSplitShaderIdentifier,
        arg("identifier"));
    def("FsHelpersDiscoverShaderNodes", _WrapFsHelpersDiscoverShaderNodes,
        (args("searchPaths"),
        args("allowedExtensions"),
        args("followSymlinks") = true,
        args("context") = TfWeakPtr<SdrDiscoveryPluginContext>()));
    def("FsHelpersDiscoverFiles", SdrFsHelpersDiscoverFiles,
        (args("searchPaths"),
        args("allowedExtensions"),
        args("followSymlinks") = true),
        return_value_policy<TfPySequenceToList>());
}
