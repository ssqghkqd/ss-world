$input a_position, a_color0
$output v_color0

#include <bgfx_shader.sh>


void main()
{
    // 传递颜色到片段着色器
    v_color0 = a_color0;
    
    // 计算顶点位置（使用默认的模型视图投影矩阵）
    gl_Position = vec4(a_position, 1.0);
}