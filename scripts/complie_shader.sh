#!/bin/sh

cd $WORKPATH/assets/shaders
bgfx-shaderc --platform linux -p spirv -i ./ --type vert -o vs.bin -f vs.sc 
bgfx-shaderc --platform linux -p spirv -i ./ --type frag -o fs.bin -f fs.sc 
