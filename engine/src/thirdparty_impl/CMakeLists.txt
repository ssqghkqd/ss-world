add_library(miniaudio STATIC ma.c)


target_include_directories(miniaudio PRIVATE
        $<BUILD_INTERFACE:${CMAKE_SOURCE_DIR}/thirdparty>
        $<BUILD_INTERFACE:/usr/include/opus>
        
)

target_sources( miniaudio PRIVATE
    ${CMAKE_SOURCE_DIR}/thirdparty/miniaudio/extras/decoders/libopus/miniaudio_libopus.c
    ${CMAKE_SOURCE_DIR}/thirdparty/miniaudio/extras/decoders/libvorbis/miniaudio_libvorbis.c

)