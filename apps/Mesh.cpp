#include "Mesh.h"
#include <math.h>
#include <iostream>


Line::Line(int maxVertices, std::vector<Eigen::Vector3f> vertices) : 
	m_maxVertices(maxVertices), m_vertices(vertices), m_primitiveMode(GL_LINES)
{
	m_model = Eigen::Affine3f::Identity();

	int n = m_vertices.size();
	if (m_maxVertices < n)
		m_maxVertices = n;

	glGenVertexArrays(1, &m_VAO);
	glGenBuffers(1, &m_VBO);
	glBindVertexArray(m_VAO);
	glBindBuffer(GL_ARRAY_BUFFER, m_VBO);
	if (n > 0)
		glBufferData(GL_ARRAY_BUFFER, 3 * sizeof(float) * m_maxVertices, m_vertices[0].data(), GL_DYNAMIC_DRAW);
	else
		glBufferData(GL_ARRAY_BUFFER, 3 * sizeof(float) * m_maxVertices, NULL, GL_DYNAMIC_DRAW);
	glEnableVertexAttribArray(0);
	glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(GLfloat), (GLvoid*)0);
	glBindBuffer(GL_ARRAY_BUFFER, 0);
	glBindVertexArray(0);

	m_vertexBufferSize = m_maxVertices * 3 * sizeof(float);
}

void Line::Buffer()
{
	unsigned int vertexBufferSize = m_vertices.size() * sizeof(Eigen::Vector3f);
	if (vertexBufferSize <= m_vertexBufferSize)
	{
		// Can use same buffer
		glBindBuffer(GL_ARRAY_BUFFER, m_VBO);
		glBufferSubData(GL_ARRAY_BUFFER, 0, vertexBufferSize, m_vertices[0].data());
		glBindBuffer(GL_ARRAY_BUFFER, 0);
		//std::cout << "UPDATE" << std::endl;
	}
	else if (m_vertexBufferSize == 0)
	{
		CreateBuffer();
	}
	else
	{
		glDeleteVertexArrays(1, &m_VAO);
		glDeleteBuffers(1, &m_VBO);
		CreateBuffer();
	}
	//std::cout << sizeof(Vertex) <<std::endl;
}

void Line::CreateBuffer()
{
	unsigned int vertexBufferSize = m_vertices.size() * sizeof(Eigen::Vector3f);

	glGenVertexArrays(1, &m_VAO);
	glGenBuffers(1, &m_VBO);
	glBindVertexArray(m_VAO);

	glBindBuffer(GL_ARRAY_BUFFER, m_VBO);
	glBufferData(GL_ARRAY_BUFFER, vertexBufferSize, m_vertices[0].data(), GL_DYNAMIC_DRAW);
	// vertex position
	glEnableVertexAttribArray(0);
	glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(Eigen::Vector3f), (GLvoid*)0);
	// vertex normal
	//glEnableVertexAttribArray(1);
	//glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex), (GLvoid*)offsetof(Vertex, normal));
	//// vertex texture coords
	//glEnableVertexAttribArray(2);
	//glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, sizeof(Vertex), (GLvoid*)offsetof(Vertex, texCoord));

	glBindBuffer(GL_ARRAY_BUFFER, 0);
	glBindVertexArray(0);

	m_vertexBufferSize = vertexBufferSize;
}

void Line::Draw(Camera& camera)
{
	Eigen::Matrix4f mvp = camera.MVP * m_model.matrix();
	glUniformMatrix4fv(m_mvpID, 1, GL_FALSE, mvp.data());
	//Eigen::Matrix4f modelview = camera.view * m_model.matrix();
	//glUniformMatrix4fv(m_mvID, 1, GL_FALSE, modelview.data());
	//Eigen::Matrix4f normalMatrix = (modelview.inverse()).transpose();
	//glUniformMatrix4fv(m_normalID, 1, GL_FALSE, normalMatrix.data());

	glUniform4fv(m_colorID, 1, m_color.data());

	//glBindBuffer(GL_ARRAY_BUFFER, m_VBO);
	//glBufferSubData(GL_ARRAY_BUFFER, 0, 3 * sizeof(float) * m_lines.size(), m_lines.data());
	//glBindBuffer(GL_ARRAY_BUFFER, 0);

	glBindVertexArray(m_VAO);
	glDrawArrays(m_primitiveMode, 0, m_vertices.size());
	glBindVertexArray(0);
}

//Mesh::Mesh() :
//	m_model(Eigen::Affine3f::Identity()), m_color(Eigen::Vector4f(1,0,0,1)),
//	m_VAO(0), m_VBO(0), m_vertexBufferSize(0) 
//{
//}

void Mesh::Buffer()
{
	unsigned int vertexBufferSize = m_vertices.size() * sizeof(Vertex);
	if (vertexBufferSize <= m_vertexBufferSize)
	{
		// Can use same buffer
		glBindBuffer(GL_ARRAY_BUFFER, m_VBOs[0]);
		glBufferSubData(GL_ARRAY_BUFFER, 0, vertexBufferSize, m_vertices[0].position.data());
	}
	else if (m_vertexBufferSize == 0)
	{
		CreateBuffer();
	}
	else
	{
		glDeleteVertexArrays(1, &m_VAO);
		glDeleteBuffers(2, m_VBOs);
		CreateBuffer();
	}
	//std::cout << sizeof(Vertex) <<std::endl;
}

void Mesh::CreateBuffer()
{
	unsigned int vertexBufferSize = m_vertices.size() * sizeof(Vertex);

	glGenVertexArrays(1, &m_VAO);
	glGenBuffers(2, m_VBOs);
	glBindVertexArray(m_VAO);

	glBindBuffer(GL_ARRAY_BUFFER, m_VBOs[0]);
	glBufferData(GL_ARRAY_BUFFER, vertexBufferSize, m_vertices[0].position.data(), GL_DYNAMIC_DRAW);
	// vertex position
	glEnableVertexAttribArray(0);
	glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex), (GLvoid*)0);
	// vertex normal
	glEnableVertexAttribArray(1);
	glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex), (GLvoid*)offsetof(Vertex, normal));
	// vertex texture coords
	glEnableVertexAttribArray(2);
	glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, sizeof(Vertex), (GLvoid*)offsetof(Vertex, texCoord));

	glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, m_VBOs[1]);
	glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(unsigned int) * m_indices.size(), m_indices.data(), GL_DYNAMIC_DRAW);

	glBindBuffer(GL_ARRAY_BUFFER, 0);
	glBindVertexArray(0);

	m_vertexBufferSize = vertexBufferSize;
}

void Mesh::Draw(Camera& camera)
{
	//Eigen::Matrix4f mvp = camera.MVP * m_model.matrix();
	//glUniformMatrix4fv(m_mvpID, 1, GL_FALSE, mvp.data());
	//Eigen::Matrix4f modelview = camera.view * m_model.matrix();
	//glUniformMatrix4fv(m_mvID, 1, GL_FALSE, modelview.data());
	//Eigen::Matrix4f normalMatrix = (modelview.inverse()).transpose();
	//glUniformMatrix4fv(m_normalID, 1, GL_FALSE, normalMatrix.data());

	//glUniform4fv(m_colorID, 1, m_color.data());

	//Eigen::Vector4f lightPos {10.0, 10.0, 10.0, 1.0};
	//Eigen::Vector4f l = camera.view * lightPos;
	////Eigen::Vector3f lightEye(l[0],l[1],l[2]);
	//Eigen::Vector3f lightEye = Eigen::Vector3f(l[0],l[1],l[2]) / l[3];
	//glUniform3fv(m_lightID, 1, lightEye.data());

	glBindVertexArray(m_VAO);
	//glDrawArrays(m_primitiveMode, 0, m_vertices.size());
	glDrawElements(m_primitiveMode, m_indices.size(), GL_UNSIGNED_INT, 0);
	glBindVertexArray(0);
}

void GenerateSphereMesh(Mesh& mesh, float radius, int sectorCount, int stackCount)
{
	//std::vector<Vertex> vertices;
	//vertices.reserve(sectorCount * stackCount * 2 * 3);
	mesh.m_vertices.reserve(sectorCount * stackCount * 2 * 3);
	float x, y, z, xy;                              // vertex position
	float nx, ny, nz, lengthInv = 1.0f / radius;    // vertex normal
	float s, t;                                     // vertex texCoord

	float sectorStep = 2 * M_PI / float(sectorCount);
	float stackStep = M_PI / float(stackCount);
	float sectorAngle, stackAngle;

	for(int i = 0; i <= stackCount; ++i)
	{
		stackAngle = M_PI / 2 - i * stackStep;        // starting from pi/2 to -pi/2
		xy = radius * std::cos(stackAngle);             // r * cos(u)
		z = radius * std::sin(stackAngle);              // r * sin(u)

		// add (sectorCount+1) vertices per stack
		// the first and last vertices have same position and normal, but different tex coords
		for(int j = 0; j <= sectorCount; ++j)
		{
			sectorAngle = j * sectorStep;           // starting from 0 to 2pi

			Vertex vertex;

			// vertex position (x, y, z)
			x = xy * std::cos(sectorAngle);             // r * cos(u) * cos(v)
			y = xy * std::sin(sectorAngle);             // r * cos(u) * sin(v)
			vertex.position[0] = x;
			vertex.position[1] = y;
			vertex.position[2] = z;

			// normalized vertex normal (nx, ny, nz)
			nx = x * lengthInv;
			ny = y * lengthInv;
			nz = z * lengthInv;
			vertex.normal[0] = nx;
			vertex.normal[1] = ny;
			vertex.normal[2] = nz;

			// vertex tex coord (s, t) range between [0, 1]
			s = (float)j / sectorCount;
			t = (float)i / stackCount;
			vertex.texCoord[0] = s;
			vertex.texCoord[1] = t;

			mesh.m_vertices.push_back(vertex);	
		}
	}

	// generate CCW index list of sphere triangles
	//std::vector<int> indices;
	unsigned int k1, k2;
	for(int i = 0; i < stackCount; ++i)
	{
		k1 = i * (sectorCount + 1);     // beginning of current stack
		k2 = k1 + sectorCount + 1;      // beginning of next stack

		for(int j = 0; j < sectorCount; ++j, ++k1, ++k2)
		{
			// 2 triangles per sector excluding first and last stacks
			// k1 => k2 => k1+1
			if(i != 0)
			{
				//mesh.m_vertices.push_back(vertices[k1]);
				//mesh.m_vertices.push_back(vertices[k2]);
				//mesh.m_vertices.push_back(vertices[k1 + 1]);
				mesh.m_indices.push_back(k1);
				mesh.m_indices.push_back(k2);
				mesh.m_indices.push_back(k1 + 1);
			}

			// k1+1 => k2 => k2+1
			if(i != (stackCount-1))
			{
				//mesh.m_vertices.push_back(vertices[k1 + 1]);
				//mesh.m_vertices.push_back(vertices[k2]);
				//mesh.m_vertices.push_back(vertices[k2 + 1]);
				mesh.m_indices.push_back(k1 + 1);
				mesh.m_indices.push_back(k2);
				mesh.m_indices.push_back(k2 + 1);
			}
		}
	}
}

void GenerateAABBMesh(Mesh& mesh, const AABB& aabb)
{
	// Need overall 8 vertices	
	mesh.m_vertices.reserve(8);

	// 2 vertices availble trough min, max. 6 left
	float dx = aabb.max[0] - aabb.min[0];
	float dy = aabb.max[1] - aabb.min[1];
	float dz = aabb.max[2] - aabb.min[2];

	Vertex v[8];
	v[0].position = aabb.min;
	v[0].normal = Eigen::Vector3f(-1,-1,-1);
	v[1].position = aabb.min + Eigen::Vector3f(dx,0,0);
	v[1].normal = Eigen::Vector3f(1,-1,-1);
	v[2].position = aabb.min + Eigen::Vector3f(dx,dy,0);
	v[2].normal = Eigen::Vector3f(1,1,-1);
	v[3].position = aabb.min + Eigen::Vector3f(0,dy,0);
	v[3].normal = Eigen::Vector3f(-1,1,-1);

	v[4].position = aabb.min + Eigen::Vector3f(0,0,dz);
	v[4].normal = Eigen::Vector3f(-1,-1,1);
	v[5].position = aabb.min + Eigen::Vector3f(dx,0,dz);
	v[5].normal = Eigen::Vector3f(1,-1,1);
	v[6].position = aabb.min + Eigen::Vector3f(dx,dy,dz);
	v[6].normal = Eigen::Vector3f(1,1,1);
	v[7].position = aabb.min + Eigen::Vector3f(0,dy,dz);
	v[7].normal = Eigen::Vector3f(-1,1,1);

	//// Back vertices	
	//mesh.m_vertices.push_back(aabb.min);														// 0
	//mesh.m_vertices.push_back(aabb.min + Eigen::Vector3f(dx,0,0));  // 1
	//mesh.m_vertices.push_back(aabb.min + Eigen::Vector3f(dx,dy,0)); // 2
	//mesh.m_vertices.push_back(aabb.min + Eigen::Vector3f(0,dy,0));	// 3

	//// Front vertices
	//mesh.m_vertices.push_back(aabb.min + Eigen::Vector3f(0,0,dz));	// 4
	//mesh.m_vertices.push_back(aabb.min + Eigen::Vector3f(dx,0,dz)); // 5
	//mesh.m_vertices.push_back(aabb.min + Eigen::Vector3f(dx,dy,dz));// 6
	//mesh.m_vertices.push_back(aabb.min + Eigen::Vector3f(0,dy,dz));	// 7
	
	for (int i=0;i<8;i++)
	{
		v[i].normal.normalize();
		v[i].texCoord = Eigen::Vector2f(0,0);
		mesh.m_vertices.push_back(v[i]);
	}

	//
	//		3---2
	//	/	|	/	|
	//	7	| 6 |
	// 	| 0-+-1
	//	|/  | /
	//	4---5
	// Six faces
	
	// Front
	mesh.m_indices.push_back(4);
	mesh.m_indices.push_back(5);
	mesh.m_indices.push_back(6);

	mesh.m_indices.push_back(6);
	mesh.m_indices.push_back(7);
	mesh.m_indices.push_back(4);

	// Back
	mesh.m_indices.push_back(3);
	mesh.m_indices.push_back(2);
	mesh.m_indices.push_back(1);
	
	mesh.m_indices.push_back(1);
	mesh.m_indices.push_back(0);
	mesh.m_indices.push_back(3);

	// Top
	mesh.m_indices.push_back(7);
	mesh.m_indices.push_back(6);
	mesh.m_indices.push_back(2);

	mesh.m_indices.push_back(2);
	mesh.m_indices.push_back(3);
	mesh.m_indices.push_back(7);

	// Bottom
	mesh.m_indices.push_back(0);
	mesh.m_indices.push_back(1);
	mesh.m_indices.push_back(5);
	
	mesh.m_indices.push_back(5);
	mesh.m_indices.push_back(4);
	mesh.m_indices.push_back(0);
	
	// Right
	mesh.m_indices.push_back(5);
	mesh.m_indices.push_back(1);
	mesh.m_indices.push_back(2);
	
	mesh.m_indices.push_back(2);
	mesh.m_indices.push_back(6);
	mesh.m_indices.push_back(5);

	// Left
	mesh.m_indices.push_back(0);
	mesh.m_indices.push_back(4);
	mesh.m_indices.push_back(7);
	
	mesh.m_indices.push_back(7);
	mesh.m_indices.push_back(3);
	mesh.m_indices.push_back(0);
}


void GenerateAABBFromLeavesV7(std::vector<NodeV7*> leaves, std::vector<Mesh>& meshes)
{
	for (NodeV7* leaf : leaves)
	{
		Mesh tmp;
		meshes.push_back(tmp);
		Mesh& mesh = meshes.back();
		//mesh.m_model = Eigen::Translation3f(leaf->bv.pos);
		//mesh.m_model = Eigen::Translation3f(5,0,0);
		//GenerateSphereMesh(mesh, leaf->bv.r, 20, 20);
		GenerateAABBMesh(mesh, leaf->bv);
	}
}

void GenerateAABBFromTreeV7(NodeV7* root, std::vector<Mesh>& meshes)
{
	if (root == NULL)
	{
		std::cout << "NULL should not happen" << std::endl;
		return;
	}
	Mesh tmp;
	meshes.push_back(tmp);
	Mesh& mesh = meshes.back();
	//mesh.m_model = Eigen::Translation3f(root->bv.pos);
	//mesh.m_model = Eigen::Translation3f(3,0,0);
	//GenerateSphereMesh(mesh, root->bv.r, 20, 20);
	GenerateAABBMesh(mesh, root->bv);
	if (root->type == LEAF)
	{
		return;
	}
	GenerateAABBFromTreeV7(root->left, meshes);
	GenerateAABBFromTreeV7(root->right, meshes);
}
