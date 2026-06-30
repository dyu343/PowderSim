#version 330

uniform uint viewportWidth;
uniform uint viewportHeight;

in vec3 vertexPosition;
in vec2 vertexTexCoord; // tex coord depends on dimensions of rectangle.
in vec4 vertexColor;

uniform mat4 mvp;

out vec2 fragTexCoord;
out vec4 fragColor;

void main()
{
    fragTexCoord = vertexTexCoord;
    fragColor = vertexColor;
    gl_Position = mvp*vec4(vertexPosition, 1.0);
}