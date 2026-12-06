#version 330 core

in vec3 pass_frag;
in vec2 pass_texture;
in vec3 pass_normal;


struct Material {
    vec3 diffuse;
    vec3 ambient;
    vec3 specular;
    float shininess;
    float opacity;

    bool has_diffuse_tex;
    sampler2D diffuse_sampler;

    bool has_specular_tex;
    sampler2D specular_sampler;

    bool has_normal_tex;
    sampler2D normal_sampler;
}; uniform Material u_material;

uniform vec3 u_light_color;
uniform vec3 u_light_source;
uniform int  u_light_affects;
uniform vec3 u_camera_position;

uniform int  u_hovered;

out vec4 color;

void main() {
  float gamma = 2.2;
  float ambient_factor = 0.15;

  // ambient
  vec3 ambient = u_material.ambient;

  // diffuse
  vec3 light_direction = normalize(u_light_source - pass_frag);
  vec3 normal = normalize(pass_normal);
  
  float diff = max(dot(normal, light_direction), 0.0);
  vec3 diffuse = u_material.diffuse;
  if (u_light_affects == 1) diffuse *= diff + ambient_factor;
  if (u_material.has_diffuse_tex) diffuse *= texture2D(u_material.diffuse_sampler, pass_texture).rgb;
  //diffuse = pow(diffuse, vec3(gamma));

  // specular
  vec3 view_direction = normalize(u_camera_position - pass_frag);
  vec3 halfway_direction = normalize(view_direction + light_direction);
  vec3 reflection_direction = reflect(-light_direction, normal);
  
  float spec = pow(max(dot(view_direction, halfway_direction), 0.0), u_material.shininess);
  vec3 specular = u_material.specular;
  if (u_light_affects == 1) specular *= (spec + ambient_factor) * u_light_color;

  color = vec4(diffuse + specular, 1.f);

  if (u_hovered == 1) {
    color.x += 0.05f;
    color.z += 0.05f;
  }


//  color += vec4(0.07, 0.07, 0.07, 0.0);

  //color = vec4(hashColor(gl_PrimitiveID), 1.0);
  ////color = vec4(0.2, 0.2, 0.2, 1.0);

  //if (u_hovered == 1) {
  //  color += vec4(0.3, 0.0, 0.6, 0.0);
  //  if (color.x > 1.0) color.x = 1.0;
  //  if (color.z > 1.0) color.z = 1.0;
  //}

}

/*

vec3 hashColor(int id) {
    uint x = uint(id) + 1u;
    // Jenkins' one-at-a-time hash variant for good bit dispersion
    x += (x << 10u);
    x ^= (x >> 6u);
    x += (x << 3u);
    x ^= (x >> 11u);
    x += (x << 15u);
    
    // Extract 8-bit channels and normalize to [0.0, 1.0]
    float r = float((x & 0x000000FFu)) / 255.0;
    float g = float((x & 0x0000FF00u) >> 8u) / 255.0;
    float b = float((x & 0x00FF0000u) >> 16u) / 255.0;
    
    return vec3(r, g, b);
}

*/