::3d普通
glslc.exe shader_pbr.vert -o vert.spv
glslc.exe shader_pbr.frag -o frag.spv
copy vert.spv ..\res\dl\shader\
copy frag.spv ..\res\dl\shader\
del vert.spv
del frag.spv

::3d骨骼
glslc.exe shader_pbr.vert -D=BONE -o vert_bone.spv
glslc.exe shader_pbr.frag -D=BONE -o frag_bone.spv
copy vert_bone.spv ..\res\dl\shader\
copy frag_bone.spv ..\res\dl\shader\
del vert_bone.spv
del frag_bone.spv

::2d
glslc.exe shader_2d.vert -o vert_2d.spv
glslc.exe shader_2d.frag -o frag_2d.spv
glslc.exe shader_2d_gray.frag -o frag_2d_gray.spv
copy vert_2d.spv ..\res\dl\shader\
copy frag_2d.spv ..\res\dl\shader\
copy frag_2d_gray.spv ..\res\dl\shader\
del vert_2d.spv
del frag_2d.spv
del frag_2d_gray.spv

::gfx
glslc.exe shader_gfx.vert -o vert_gfx.spv
glslc.exe shader_gfx.frag -o frag_gfx.spv
copy vert_gfx.spv ..\res\dl\shader\
copy frag_gfx.spv ..\res\dl\shader\
del vert_gfx.spv
del frag_gfx.spv

pause 