
#version 330 core

out vec4 FragColor;

in vec3 ourColor;
in vec3 FragPos;
in vec3 LocalPos;

uniform sampler2D ourTexture;

// Environment Light
uniform vec3 environmentColor;

// Point Light
uniform vec3 pointLightPosition;
uniform vec3 pointLightColor;
uniform float pointLightIntensity;
uniform float pointLightRadius;
uniform bool pointLightEnabled;

void main()
{
    // Нормаль поверхности
    vec3 normal = normalize(cross(
        dFdx(FragPos),
        dFdy(FragPos)
    ));

    // UV-координаты текстуры
    vec3 localNormal = normalize(cross(
        dFdx(LocalPos),
        dFdy(LocalPos)
    ));

    vec3 absNormal = abs(localNormal);

    vec2 uv;

    if (absNormal.x >= absNormal.y && absNormal.x >= absNormal.z)
    {
        uv = LocalPos.yz;
    }
    else if (absNormal.y >= absNormal.x && absNormal.y >= absNormal.z)
    {
        uv = LocalPos.xz;
    }
    else
    {
        uv = LocalPos.xy;
    }

    uv += vec2(0.5);

    vec4 texColor = texture(ourTexture, uv);

    // Начальное окружающее освещение
    vec3 lighting = environmentColor;

    // Point Light
    if (pointLightEnabled)
    {
        vec3 lightVector = pointLightPosition - FragPos;

        float distanceToLight = length(lightVector);

        vec3 lightDir = normalize(lightVector);

        float diffuse = max(dot(normal, lightDir), 0.0);

        float radius = max(pointLightRadius, 0.001);

        float attenuation = clamp(
            1.0 - distanceToLight / radius,
            0.0,
            1.0
        );

        attenuation *= attenuation;

        lighting += pointLightColor *
                    diffuse *
                    pointLightIntensity *
                    attenuation;
    }

    // Финальный цвет
    vec3 finalColor = texColor.rgb * lighting;

    FragColor = vec4(finalColor, texColor.a);
}