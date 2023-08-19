::3d普通
glslc.exe shader.vert -o vert.spv
glslc.exe shader.frag -o frag.spv
copy vert.spv ..\res\shader\
copy frag.spv ..\res\shader\
del vert.spv
del frag.spv

::3d骨骼
glslc.exe shader.vert -D=BONE -o vert_bone.spv
glslc.exe shader.frag -D=BONE -o frag_bone.spv
copy vert_bone.spv ..\res\shader\
copy frag_bone.spv ..\res\shader\
del vert_bone.spv
del frag_bone.spv

glslc.exe shader_2d.vert -o vert_2d.spv
glslc.exe shader_2d.frag -o frag_2d.spv
copy vert_2d.spv ..\res\shader\
copy frag_2d.spv ..\res\shader\
del vert_2d.spv
del frag_2d.spv

glslc.exe shader_gfx.vert -o vert_gfx.spv
glslc.exe shader_gfx.frag -o frag_gfx.spv
copy vert_gfx.spv ..\res\shader\
copy frag_gfx.spv ..\res\shader\
del vert_gfx.spv
del frag_gfx.spv

pause 