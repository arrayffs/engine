#include <Material/Material.h>
#include <Utility/GLConfig.h>
#include <glm/ext.hpp>

Material::Material(aiMaterial* mat)
{
  aiColor3D color{ };
  aiString  path{ };
  std::string dir = "res/Models/";

  if (mat->Get(AI_MATKEY_COLOR_DIFFUSE, color) == AI_SUCCESS) _diffuse = { color.r, color.g, color.b };
  if (mat->Get(AI_MATKEY_COLOR_AMBIENT, color) == AI_SUCCESS)
    _ambient = glm::clamp(glm::vec3(color.r, color.g, color.b), glm::vec3(0.f), glm::vec3(0.2f));
  if (mat->Get(AI_MATKEY_COLOR_EMISSIVE, color) == AI_SUCCESS) _emissive = { color.r, color.g, color.b };

  mat->Get(AI_MATKEY_SHININESS, _shininess);
  _shininess = glm::max(_shininess, 1.f);
  mat->Get(AI_MATKEY_OPACITY, _opacity);

  if (mat->GetTexture(aiTextureType_DIFFUSE, 0, &path) == AI_SUCCESS) {
    
    _diffuse_tex = Texture(GL_TEXTURE_2D, dir + std::string(path.C_Str()));
    _diffuse = glm::vec3(1.f);
  }
  else if (mat->GetTexture(aiTextureType_OPACITY, 0, &path) == AI_SUCCESS) {
    _diffuse_tex = Texture(GL_TEXTURE_2D, dir + std::string(path.C_Str()));
    _diffuse = glm::vec3(1.f);
  }

  if (mat->GetTexture(aiTextureType_SPECULAR, 0, &path) == AI_SUCCESS) {
    _specular_tex = Texture(GL_TEXTURE_2D, dir + std::string(path.C_Str()));
    _specular = glm::vec3(1.f);
  }
  if (mat->GetTexture(aiTextureType_NORMALS, 0, &path) == AI_SUCCESS) _normal_tex = Texture(GL_TEXTURE_2D, dir + std::string(path.C_Str()));

  if (!_normal_tex._valid_texture &&
    mat->GetTexture(aiTextureType_HEIGHT, 0, &path) == AI_SUCCESS)
    _normal_tex = Texture(GL_TEXTURE_2D, dir + std::string(path.C_Str()));

  _id = generate_hash();
}

UNIQUE_MAT_ID Material::generate_hash(const glm::vec3& diffuse, const glm::vec3& ambient, const glm::vec3& specular, const glm::vec3& emissive)
{
  glm::vec3 _ = specular + diffuse + ambient + emissive;
  return _.x + _.y + _.z;
}

UNIQUE_MAT_ID Material::generate_hash()
{
  return generate_hash(_diffuse, _ambient, _specular, _emissive);
}

void Material::bind(int program_id)
{
  if (_diffuse_tex._valid_texture) _diffuse_tex.bind(GL_TEXTURE0);
  if (_specular_tex._valid_texture) _specular_tex.bind(GL_TEXTURE1);
  if (_normal_tex._valid_texture) _normal_tex.bind(GL_TEXTURE2);

  static int cached_program_id = 0;

  struct uniform_fields_t
  {
    int diffuse;
    int ambient;
    int specular;
    int shininess;
    int opacity;

    int has_diffuse_tex;
    int has_specular_tex;
    int has_normal_tex;
    
    int diffuse_sampler;
    int specular_sampler;
    int normal_sampler;
  }; static uniform_fields_t uniform_fields{ };

  if (!cached_program_id || cached_program_id != program_id + 1) {
    cached_program_id = program_id + 1;

    uniform_fields.diffuse    = glGetUniformLocation(program_id, "u_material.diffuse");
    uniform_fields.ambient    = glGetUniformLocation(program_id, "u_material.ambient");
    uniform_fields.specular   = glGetUniformLocation(program_id, "u_material.specular");
    uniform_fields.shininess  = glGetUniformLocation(program_id, "u_material.shininess");
    uniform_fields.opacity    = glGetUniformLocation(program_id, "u_material.opacity");
    
    uniform_fields.has_diffuse_tex  = glGetUniformLocation(program_id, "u_material.has_diffuse_tex");
    uniform_fields.has_specular_tex = glGetUniformLocation(program_id, "u_material.has_specular_tex");
    uniform_fields.has_normal_tex   = glGetUniformLocation(program_id, "u_material.has_normal_tex");
    
    uniform_fields.diffuse_sampler  = glGetUniformLocation(program_id, "u_material.diffuse_sampler");
    uniform_fields.specular_sampler = glGetUniformLocation(program_id, "u_material.specular_sampler");
    uniform_fields.normal_sampler   = glGetUniformLocation(program_id, "u_material.normal_sampler");
  }
  
  glUniform3fv(uniform_fields.diffuse, 1, glm::value_ptr(_diffuse));
  glUniform3fv(uniform_fields.specular, 1, glm::value_ptr(_specular));
  glUniform1f(uniform_fields.shininess, _shininess);
  glUniform1f(uniform_fields.opacity, _opacity);

  glUniform1i(uniform_fields.has_diffuse_tex, _diffuse_tex._valid_texture ? 1 : 0);
  glUniform1i(uniform_fields.has_specular_tex, _specular_tex._valid_texture ? 1 : 0);
  glUniform1i(uniform_fields.has_normal_tex, _normal_tex._valid_texture ? 1 : 0);

  glUniform1i(uniform_fields.diffuse_sampler, 0);
  glUniform1i(uniform_fields.specular_sampler, 1);
  glUniform1i(uniform_fields.normal_sampler, 2);

  //set_uniform_1i("u_material.has_diffuse_tex", _has_diffuse ? 1 : 0);
  //set_uniform_1i("u_material.has_specular_tex", _has_specular ? 1 : 0);
  //set_uniform_1i("u_material.has_normal_tex", _has_normal ? 1 : 0);
}
