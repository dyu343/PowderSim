#version 330

in vec2 fragTexCoord;
in vec4 fragColor;

uniform sampler2D texture0;
uniform vec4 colDiffuse;
uniform float iTime;

out vec4 finalColor;

// 0-1
float random(vec2 st) {
    return fract(sin(dot(st.xy, vec2(12.9898, 78.233))) * 43758.5453123);
}

void main()
{
    vec2 animatedCoord = fragTexCoord + vec2(iTime * 0.05, iTime * 0.02);
    float r = 0.0;

    vec4 texelColor = texture(texture0, fragTexCoord);

    r = (2.0 * random(fragTexCoord) - 0.5) / 4;

    // Only animate water pixels.
    if (texelColor.rgb == vec3(44.0 / 255.0, 144.0 / 255.0, 203.0 / 255.0)) {
        r = (2.0 * random(animatedCoord) - 0.5) / 4;
    }
    
    // Remove texture from CellType::EMPTY cells.
    if (texelColor.rgb == vec3(0.0 / 255, 0.0 / 255, 0.0 / 255)) {
        r = 0;
    }
    finalColor = texelColor + vec4(r,r,r,0.0);
}