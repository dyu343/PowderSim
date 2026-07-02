#version 330

in vec2 fragTexCoord;
in vec4 fragColor;

uniform sampler2D texture0;
uniform vec4 colDiffuse;

out vec4 finalColor;

// 0-1
float random(vec2 st) {
    return fract(sin(dot(st.xy, vec2(12.9898, 78.233))) * 43758.5453123);
}

void main()
{
    float r = (2.0*random(fragTexCoord) - 0.5) / 4;

    vec4 texelColor = texture(texture0, fragTexCoord);

    // Check for empty pixel.
    if (texelColor == vec4(0.0, 0.0, 0.0, 1.0)) {
        r = 0;
    }
    finalColor = texelColor + vec4(r,r,r,0.0);
}