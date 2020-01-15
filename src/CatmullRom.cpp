#include "CatmullRom.h"
#include <iostream>
//#include "SplineCollDet.h"


float CatmullRom::GetT(float t, float alpha, Eigen::Vector3f p0, Eigen::Vector3f p1)
{
	return std::pow( (p1-p0).norm(), alpha ) + t; 
}

void CatmullRom::Evaluate(std::vector<Eigen::Vector3f>& controlPoints,
		std::vector<Eigen::Vector3f>& splinePoints, int nSegments, float alpha)
{
	Eigen::Vector3f& p0 = controlPoints[0];
	Eigen::Vector3f& p1 = controlPoints[1];
	Eigen::Vector3f& p2 = controlPoints[2];
	Eigen::Vector3f& p3 = controlPoints[3];

	//float t0 = 0.0f;
	//float t1 = GetT(t0, alpha, p0, p1);
	//float t2 = GetT(t1, alpha, p1, p2);
	//float t3 = GetT(t2, alpha, p2, p3);

	//float delta = (t2-t1) / float(nSegments);

	////splinePoints.reserve(nSegments);
	////Eigen::Vector3f* points = new Eigen::Vector3f[nSegments];
	////int i = 0;
	//for (float t=t1; t<t2; t+=delta)
	//{
	//	Eigen::Vector3f A1 = (t1-t)/(t1-t0)*p0 + (t-t0)/(t1-t0)*p1;
	//	Eigen::Vector3f A2 = (t2-t)/(t2-t1)*p1 + (t-t1)/(t2-t1)*p2;
	//	Eigen::Vector3f A3 = (t3-t)/(t3-t2)*p2 + (t-t2)/(t3-t2)*p3;

	//	Eigen::Vector3f B1 = (t2-t)/(t2-t0)*A1 + (t-t0)/(t2-t0)*A2;
	//	Eigen::Vector3f B2 = (t3-t)/(t3-t1)*A2 + (t-t1)/(t3-t1)*A3;

	//	Eigen::Vector3f C = (t2-t)/(t2-t1)*B1 + (t-t1)/(t2-t1)*B2;
	//	//points[i] = (t2-t)/(t2-t1)*B1 + (t-t1)/(t2-t1)*B2;

	//	splinePoints.push_back(C);
	//}
	
	float t0 = 0.0f;
	float t1 = GetT(t0, alpha, p0, p1);
	float t2 = GetT(t1, alpha, p1, p2);
	float t3 = GetT(t2, alpha, p2, p3);

	//Eigen::Vector4f t_vec{t0,t1,t2,t3};

	static float te = 0.5f;
	static Eigen::Matrix4f M = (Eigen::Matrix4f() << 0.f, 1.f, 0.f, 0.f, 
																								-te, 0.f, te, 0.f,
																								2.f*te, te-3.f, 3.f-2.f*te, -te,
																							 	-te, 2.f-te, te-2.f, te).finished();

	Eigen::Matrix<float,4,3> P;
	P.row(0) = p0;
	P.row(1) = p1;
	P.row(2) = p2;
	P.row(3) = p3;

	Eigen::Matrix<float,4,3> PM = M * P;
	
	//float delta = (t2-t1) / float(nSegments);
	float delta = 1.0f / float(nSegments);

	//splinePoints.reserve(nSegments+1);
	splinePoints.push_back(p1);
	//Eigen::Vector3f* points = new Eigen::Vector3f[nSegments];
	//int i = 0;
	//for (float t=t1; t<t2; t+=delta)
	for (float t=delta; t<1.0f; t+=delta)
	{
		//Eigen::Vector3f A1 = (t1-t)/(t1-t0)*p0 + (t-t0)/(t1-t0)*p1;
		//Eigen::Vector3f A2 = (t2-t)/(t2-t1)*p1 + (t-t1)/(t2-t1)*p2;
		//Eigen::Vector3f A3 = (t3-t)/(t3-t2)*p2 + (t-t2)/(t3-t2)*p3;

		//Eigen::Vector3f B1 = (t2-t)/(t2-t0)*A1 + (t-t0)/(t2-t0)*A2;
		//Eigen::Vector3f B2 = (t3-t)/(t3-t1)*A2 + (t-t1)/(t3-t1)*A3;

		//Eigen::Vector3f C = (t2-t)/(t2-t1)*B1 + (t-t1)/(t2-t1)*B2;
		//points[i] = (t2-t)/(t2-t1)*B1 + (t-t1)/(t2-t1)*B2;
		//
		//Eigen::Transpose<Eigen::Vector3f> C = t.transpose() * P;
		//Eigen::Matrix<float,1,3> C = t_vec * P;
		float t_2 = t * t;
		float t_3 = t_2 * t;
		Eigen::Matrix<float,1,4> t_vec{1,t,t_2,t_3};
		Eigen::Vector3f C = t_vec * PM;

		splinePoints.push_back(C);
	}
	//splinePoints.push_back(p2);
}


//CatmullRom::CatmullRom(std::vector<Eigen::Vector3f> controlPoints) :
//	m_controlPoints(controlPoints), m_nSegments(30), m_alpha(0), m_radiusRod(0.1),
//	m_splinePoints(m_line.m_vertices), m_vertexBufferSize(0)
//{
//	m_model = Eigen::Affine3f::Identity();
//	m_line.m_primitiveMode = GL_LINE_STRIP;
//}
//
//CatmullRom::~CatmullRom()
//{
//}
//
//void CatmullRom::InterpolateSpline()
//{
//	//float delta = 1.0 / float(m_nSegments);
//	//for(int i=0;i<=m_nSegments;i++)
//	//{
//	//	m_splinePoints.emplace_back((*this)(delta * i));
//	//}
//	m_splinePoints.clear();
//	m_splinePoints.reserve((m_controlPoints.size()-3) * m_nSegments);
//
//	for (int i=0; i<m_controlPoints.size()-3; i++)
//		Evaluate(m_controlPoints[i], m_controlPoints[i+1], m_controlPoints[i+2], m_controlPoints[i+3]);
//}
//
//void CatmullRom::Evaluate(Eigen::Vector3f p0, Eigen::Vector3f p1, Eigen::Vector3f p2, Eigen::Vector3f p3)
//{
//	//float t0 = 0.0f;
//	//float t1 = GetT(t0, m_alpha, p0, p1);
//	//float t2 = GetT(t1, m_alpha, p1, p2);
//	//float t3 = GetT(t2, m_alpha, p2, p3);
//
//	//float delta = (t2-t1) / float(m_nSegments);
//
//	//for (float t=t1; t<t2; t+=delta)
//	//{
//	//	Eigen::Vector3f A1 = (t1-t)/(t1-t0)*p0 + (t-t0)/(t1-t0)*p1;
//	//	Eigen::Vector3f A2 = (t2-t)/(t2-t1)*p1 + (t-t1)/(t2-t1)*p2;
//	//	Eigen::Vector3f A3 = (t3-t)/(t3-t2)*p2 + (t-t2)/(t3-t2)*p3;
//
//	//	Eigen::Vector3f B1 = (t2-t)/(t2-t0)*A1 + (t-t0)/(t2-t0)*A2;
//	//	Eigen::Vector3f B2 = (t3-t)/(t3-t1)*A2 + (t-t1)/(t3-t1)*A3;
//
//	//	Eigen::Vector3f C = (t2-t)/(t2-t1)*B1 + (t-t1)/(t2-t1)*B2;
//
//	//	m_splinePoints.push_back(C);
//	//}
//	float t0 = 0.0f;
//	float t1 = GetT(t0, m_alpha, p0, p1);
//	float t2 = GetT(t1, m_alpha, p1, p2);
//	float t3 = GetT(t2, m_alpha, p2, p3);
//
//	//Eigen::Vector4f t_vec{t0,t1,t2,t3};
//
//	static float te = 0.5f;
//	static Eigen::Matrix4f M = (Eigen::Matrix4f() << 0.f, 1.f, 0.f, 0.f, 
//																								-te, 0.f, te, 0.f,
//																								2.f*te, te-3.f, 3.f-2.f*te, -te,
//																							 	-te, 2.f-te, te-2.f, te).finished();
//
//	Eigen::Matrix<float,4,3> P;
//	P.row(0) = p0;
//	P.row(1) = p1;
//	P.row(2) = p2;
//	P.row(3) = p3;
//
//	Eigen::Matrix<float,4,3> PM = M * P;
//	
//	//float delta = (t2-t1) / float(m_nSegments);
//	float delta = 1.0f / float(m_nSegments);
//
//	//splinePoints.reserve(nSegments);
//	//Eigen::Vector3f* points = new Eigen::Vector3f[nSegments];
//	//int i = 0;
//	for (float t=0; t<1; t+=delta)
//	{
//		//Eigen::Vector3f A1 = (t1-t)/(t1-t0)*p0 + (t-t0)/(t1-t0)*p1;
//		//Eigen::Vector3f A2 = (t2-t)/(t2-t1)*p1 + (t-t1)/(t2-t1)*p2;
//		//Eigen::Vector3f A3 = (t3-t)/(t3-t2)*p2 + (t-t2)/(t3-t2)*p3;
//
//		//Eigen::Vector3f B1 = (t2-t)/(t2-t0)*A1 + (t-t0)/(t2-t0)*A2;
//		//Eigen::Vector3f B2 = (t3-t)/(t3-t1)*A2 + (t-t1)/(t3-t1)*A3;
//
//		//Eigen::Vector3f C = (t2-t)/(t2-t1)*B1 + (t-t1)/(t2-t1)*B2;
//		//points[i] = (t2-t)/(t2-t1)*B1 + (t-t1)/(t2-t1)*B2;
//		//
//		//Eigen::Transpose<Eigen::Vector3f> C = t.transpose() * P;
//		//Eigen::Matrix<float,1,3> C = t_vec * P;
//		float t_2 = t * t;
//		float t_3 = t_2 * t;
//		Eigen::Matrix<float,1,4> t_vec{1,t,t_2,t_3};
//		Eigen::Vector3f C = t_vec * PM;
//
//		m_splinePoints.push_back(C);
//	}
//}



//void CatmullRom::CalculateSegment(int segmentN, std::vector<Eigen::Vector3f>& splinePoints)
//{
////	int index = segmentN * 4;
////	Eigen::Vector3f p0,p1,p2,p3;
////	p0 = m_controlPoints[index];
////	p1 = m_controlPoints[index+1];
////	p2 = m_controlPoints[index+2];
////	p3 = m_controlPoints[index+3];
////	
////	float t0 = 0.0f;
////	float t1 = GetT(t0, p0, p1);
////	float t2 = GetT(t1, p1, p2);
////	float t3 = GetT(t2, p2, p3);
////
////	float delta = (t2-t1) / float(m_nSegments);
////
////	for (float t=t1; t<t2; t+=delta)
////	{
////		Eigen::Vector3f A1 = (t1-t)/(t1-t0)*p0 + (t-t0)/(t1-t0)*p1;
////		Eigen::Vector3f A2 = (t2-t)/(t2-t1)*p1 + (t-t1)/(t2-t1)*p2;
////		Eigen::Vector3f A3 = (t3-t)/(t3-t2)*p2 + (t-t2)/(t3-t2)*p3;
////
////		Eigen::Vector3f B1 = (t2-t)/(t2-t0)*A1 + (t-t0)/(t2-t0)*A2;
////		Eigen::Vector3f B2 = (t3-t)/(t3-t1)*A2 + (t-t1)/(t3-t1)*A3;
////
////		Eigen::Vector3f C = (t2-t)/(t2-t1)*B1 + (t-t1)/(t2-t1)*B2;
////
////		splinePoints.push_back(C);
////	}
//}

//void CatmullRom::CalculateAllBoundingSpheres(std::vector<Sphere>& spheres)
//{
////	spheres.clear();
////	spheres.reserve((m_controlPoints.size()-3));
////	for (int i=0; i<m_controlPoints.size()-3; i++)
////	{
////		Eigen::Vector3f p0,p1,p2,p3;
////		p0 = m_controlPoints[i];
////		p1 = m_controlPoints[i+1];
////		p2 = m_controlPoints[i+2];
////		p3 = m_controlPoints[i+3];
////
////		Eigen::Vector3f h = p2 - p1;
////		Eigen::Vector3f pos = (h * 0.5) + p1;
////		float radius2 = h.squaredNorm();
////		spheres.push_back( {pos, radius2} );
////	}
//}


//void CatmullRom::BufferSpline()
//{
//	//glGenVertexArrays(1, &m_VAO_Line);
//	//GLuint VBO;
//	//glGenBuffers(1, &VBO);
//	//glBindVertexArray(m_VAO_Line);
//	//glBindBuffer(GL_ARRAY_BUFFER, VBO);
//	//glBufferData(GL_ARRAY_BUFFER, 3 * sizeof(float)*m_splinePoints.size(), m_splinePoints[0].data(), GL_STATIC_DRAW);
//	//glEnableVertexAttribArray(0);
//	//glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(GLfloat), (GLvoid*)0);
//	//glBindBuffer(GL_ARRAY_BUFFER, 0);
//	//glBindVertexArray(0);
//	
//	m_line.Buffer();
//	m_line.m_model = m_model;
//	m_line.m_mvpID = m_mvpID;
//	m_line.m_colorID = m_colorID;
//	m_line.m_color = m_color;
//}

//void CatmullRom::DrawSpline(Camera& camera)
//{
//	//Eigen::Matrix4f mvp = camera.MVP * m_model.matrix();
//	//glUniformMatrix4fv(m_mvpID, 1, GL_FALSE, mvp.data());
//	//Eigen::Matrix4f modelview = camera.view * m_model.matrix();
//	//glUniformMatrix4fv(m_mvID, 1, GL_FALSE, modelview.data());
//	//Eigen::Matrix4f normalMatrix = (modelview.inverse()).transpose();
//	//glUniformMatrix4fv(m_normalID, 1, GL_FALSE, normalMatrix.data());
//
//	//glUniform4fv(m_colorID, 1, m_color.data());
//
//	//glBindVertexArray(m_VAO_Line);
//	//glDrawArrays(GL_LINE_STRIP, 0, m_splinePoints.size());
//	//glBindVertexArray(0);
//	
//	m_line.Draw(camera);
//}

//void CatmullRom::SetRodRadius(float radius)
//{
//	m_radiusRod = radius;
//	m_circle.m_radius = radius;
//	m_circle.InterpolateCircle();
//}

/*
 * Move circle along sampled spline points and generate triangles (unindexed)
 */
//void CatmullRom::InterpolateRod()
//{
//	Circle circle(m_radiusRod);
//	circle.InterpolateCircle();
//
//	std::vector<Eigen::Vector3f> gradient;
//	gradient.reserve(m_splinePoints.size());
//	CalcGradient(m_splinePoints, gradient);
//
//	//for (int i=1; i<m_splinePoints.size(); i++)
//	//{
//	//	//Eigen::Vector3f t = (m_splinePoints[i] - m_splinePoints[i-1]).normalized();			
//	//	Eigen::Vector3f t = (gradient[i]).normalized();	
//	//	Eigen::Vector3f bi = (t.cross(Eigen::Vector3f(0, 1, 0))).normalized();
//	//	Eigen::Vector3f other = (t.cross(bi)).normalized();
//	//	Eigen::Matrix3f basisCurrent;
//	//	basisCurrent.col(0) = bi;
//	//	basisCurrent.col(1) = t;
//	//	basisCurrent.col(2) = other;
//
//	//	t = (gradient[i-1]).normalized();			
//	//	bi = (t.cross(Eigen::Vector3f(0, 1, 0))).normalized();
//	//	other = (t.cross(bi)).normalized();
//	//	Eigen::Matrix3f basisLast;
//	//	basisLast.col(0) = bi;
//	//	basisLast.col(1) = t;
//	//	basisLast.col(2) = other;
//	//	for (int j=1; j<circle.m_circlePoints.size(); j++)
//	//	{
//	//		Eigen::Vector3f P1 = basisLast * circle.m_circlePoints[j-1] + m_splinePoints[i-1];
//	//		Eigen::Vector3f P2 = basisCurrent * circle.m_circlePoints[j-1] + m_splinePoints[i];
//	//		Eigen::Vector3f P3 = basisLast * circle.m_circlePoints[j] + m_splinePoints[i-1];
//	//		Eigen::Vector3f P4 = basisCurrent * circle.m_circlePoints[j] + m_splinePoints[i];
//
//	//		m_triangleVerticesRod.push_back(P1);
//	//		m_triangleVerticesRod.push_back(P2);
//	//		m_triangleVerticesRod.push_back(P3);
//
//	//		m_triangleVerticesRod.push_back(P2);
//	//		m_triangleVerticesRod.push_back(P4);
//	//		m_triangleVerticesRod.push_back(P3);
//	//	}
//	//}
//	//
//	
//	//std::vector<Eigen::Vector3f> uniqueVertices;
//	//uniqueVertices.reserve(m_splinePoints.size() * circle.m_circlePoints.size());
//	//
//	//for (int i=0; i<m_splinePoints.size(); i++)
//	//{
//	//	//Eigen::Vector3f t = (m_splinePoints[i] - m_splinePoints[i-1]).normalized();			
//	//	Eigen::Vector3f t = (gradient[i]).normalized();	
//	//	Eigen::Vector3f bi = (t.cross(Eigen::Vector3f(0, 1, 0))).normalized();
//	//	Eigen::Vector3f other = (t.cross(bi)).normalized();
//	//	Eigen::Matrix3f basisCurrent;
//	//	basisCurrent.col(0) = bi;
//	//	basisCurrent.col(1) = t;
//	//	basisCurrent.col(2) = other;
//
//	//	for (int j=0; j<circle.m_circlePoints.size(); j++)
//	//	{
//	//		Eigen::Vector3f P1 = basisCurrent * circle.m_circlePoints[j] + m_splinePoints[i];
//	//		uniqueVertices.push_back(P1);
//	//	}
//	//}
//
//	//for (int i=0; i<m_splinePoints.size(); i++)
//	//{
//	//	for (int j=0; j<circle.m_circlePoints.size(); j++)	
//	//	{
//	//	}
//	//}
//	
//	m_triangleVerticesRod.clear();
//	m_triangleIndicesRod.clear();
//	//m_triangleNormalsRod.clear();
//	
//	std::vector<float> uv_x;
//	std::vector<float> uv_y;
//
//	float duv_x = 1.0f / (circle.m_circlePoints.size() - 1.0f);  
//	float duv_y = 1.0f / (m_splinePoints.size() - 1.0f);  
//
//	//std::cout << "duv_x: " << duv_x << " | duv_y: " << duv_y << std::endl;
//
//	Eigen::Vector3f t0 = (gradient[0]).normalized();	
//	Eigen::Vector3f V0 = (t0.cross(Eigen::Vector3f(0, 1, 0))).normalized();
//	for (int i=1; i<m_splinePoints.size(); i++)
//	{
//		//Eigen::Vector3f t = (gradient[i]).normalized();	
//		//Eigen::Vector3f bi = (t.cross(Eigen::Vector3f(0, 1, 0))).normalized();
//		//Eigen::Vector3f other = (t.cross(bi)).normalized();
//		//Eigen::Matrix3f basisCurrent;
//		//basisCurrent.col(0) = bi;
//		//basisCurrent.col(1) = t;
//		//basisCurrent.col(2) = other;
//
//		//t = (gradient[i-1]).normalized();			
//		//bi = (t.cross(Eigen::Vector3f(0, 1, 0))).normalized();
//		//other = (t.cross(bi)).normalized();
//		//Eigen::Matrix3f basisLast;
//		//basisLast.col(0) = bi;
//		//basisLast.col(1) = t;
//		//basisLast.col(2) = other;
//
//		Eigen::Vector3f V1;
//		t0 = (gradient[i-1]).normalized();			
//		Eigen::Vector3f t1 = (gradient[i]).normalized();			
//		Eigen::Vector3f B = t0.cross(t1);
//		// Calc new 
//		if (B.squaredNorm() == 0)
//		{
//			V1 = V0;	
//		}
//		else
//		{
//			B.normalize();
//			float phi = std::acos(t0.dot(t1));	
//			V1 = Eigen::AngleAxisf(phi, B) * V0;
//		}
//		// Set old
//		Eigen::Matrix3f basisLast;
//		Eigen::Vector3f other = V0.cross(t0);
//		basisLast.col(0) = V0.normalized();
//		basisLast.col(1) = t0;
//		basisLast.col(2) = other.normalized();
//
//		// Set new
//		other = V1.cross(t1);
//		Eigen::Matrix3f basisCurrent;
//		basisCurrent.col(0) = V1.normalized();
//		basisCurrent.col(1) = t1;
//		basisCurrent.col(2) = other.normalized();
//
//		V0 = V1;
//
//		float currentUV_Y = duv_y * i;
//		float lastUV_Y = duv_y * (i-1);
//
//		for (int j=1; j<circle.m_circlePoints.size(); j++)
//		{
//			float currentUV_X = duv_x * j;
//			float lastUV_X = duv_x * (j-1);
//
//			// 4 Vertices
//			Vertex V1,V2,V3,V4;
//
//			V1.position = basisLast * circle.m_circlePoints[j-1] + m_splinePoints[i-1];
//			V2.position = basisCurrent * circle.m_circlePoints[j-1] + m_splinePoints[i];
//			V3.position = basisLast * circle.m_circlePoints[j] + m_splinePoints[i-1];
//			V4.position = basisCurrent * circle.m_circlePoints[j] + m_splinePoints[i];
//
//			//unsigned int index1 = AddUniqueElement(m_trianglePositionsRod, m_triangleNormalsRod, P1);
//			//unsigned int index2 = AddUniqueElement(m_trianglePositionsRod, m_triangleNormalsRod, P2);
//			//unsigned int index3 = AddUniqueElement(m_trianglePositionsRod, m_triangleNormalsRod, P3);
//			//unsigned int index4 = AddUniqueElement(m_trianglePositionsRod, m_triangleNormalsRod, P4);
//
//			V1.texCoord = Eigen::Vector2f(lastUV_X, lastUV_Y);
//			V2.texCoord = Eigen::Vector2f(lastUV_X, currentUV_Y);
//			V3.texCoord = Eigen::Vector2f(currentUV_X, lastUV_Y);
//			V4.texCoord = Eigen::Vector2f(currentUV_X, currentUV_Y);
//
//			//V1.texCoord = Eigen::Vector2f(1, 1);
//			//V2.texCoord = Eigen::Vector2f(1, 1);
//			//V3.texCoord = Eigen::Vector2f(1, 1);
//			//V4.texCoord = Eigen::Vector2f(1, 1);
//
//			unsigned int index1 = AddUniqueElement(m_triangleVerticesRod, V1);
//			unsigned int index2 = AddUniqueElement(m_triangleVerticesRod, V2);
//			unsigned int index3 = AddUniqueElement(m_triangleVerticesRod, V3);
//			unsigned int index4 = AddUniqueElement(m_triangleVerticesRod, V4);
//
//			// P2--P4
//			// | \ |
//			// |  \|
//			// P1--P3 
//			//
//			// Triangle 1
//			//m_triangleVerticesRod.push_back(P3);
//			//m_triangleVerticesRod.push_back(P1);
//			//m_triangleVerticesRod.push_back(P2);
//			m_triangleIndicesRod.push_back(index2);
//			m_triangleIndicesRod.push_back(index1);
//			m_triangleIndicesRod.push_back(index3);
//			// add normal to p3, p1, p2
//			Eigen::Vector3f normal = (V1.position-V2.position).cross(V3.position-V2.position);
//			m_triangleVerticesRod[index2].normal += normal;
//			m_triangleVerticesRod[index1].normal += normal;
//			m_triangleVerticesRod[index3].normal += normal;
//
//			//Eigen::Vector3f normal = (P1-P2).cross(P3-P2);
//			//Vertex v;
//			//v.position = P2;
//			//v.normal += normal;
//			//v.texCoord = Eigen::Vector2f(0.0, 1.0);
//			//m_triangleVerticesRod.push_back(v);
//
//			//v.position = P1;
//			//v.normal += normal;
//			//v.texCoord = Eigen::Vector2f(0.0, 0.0);
//			//m_triangleVerticesRod.push_back(v);
//
//			//v.position = P3;
//			//v.normal += normal;
//			//v.texCoord = Eigen::Vector2f(1.0, 0.0);
//			//m_triangleVerticesRod.push_back(v);
//			// Triangle 2
//			//m_triangleVerticesRod.push_back(P3);
//			//m_triangleVerticesRod.push_back(P2);
//			//m_triangleVerticesRod.push_back(P4);
//			m_triangleIndicesRod.push_back(index4);
//			m_triangleIndicesRod.push_back(index2);
//			m_triangleIndicesRod.push_back(index3);
//			// add normal to p3, p2, p4
//			normal = (V2.position-V4.position).cross(V3.position-V4.position);
//			m_triangleVerticesRod[index4].normal += normal;
//			m_triangleVerticesRod[index2].normal += normal;
//			m_triangleVerticesRod[index3].normal += normal;
//
//			
//
//			//if (m_triangleTexCoordsRod[index1][0] < 0)
//			//	m_triangleTexCoordsRod[index1] = Eigen::Vector2f(0.0, 0.0);
//			//if (m_triangleTexCoordsRod[index2][0] < 0)
//			//	m_triangleTexCoordsRod[index2] = Eigen::Vector2f(0.0, 1.0);
//			//if (m_triangleTexCoordsRod[index3][0] < 0)
//			//	m_triangleTexCoordsRod[index2] = Eigen::Vector2f(1.0, 0.0);
//			//if (m_triangleTexCoordsRod[index4][0] < 0)
//			//	m_triangleTexCoordsRod[index2] = Eigen::Vector2f(1.0, 0.0);
//		}
//	}
//
//	// Correct seem normals
//	for (int i=0; i<m_splinePoints.size(); i++)
//	{
//		int i0, i1;
//		if (i==1)	
//			i0 = 1;
//		else
//			i0= i * circle.m_circlePoints.size();
//
//		if (i==0)
//			i1 = (circle.m_circlePoints.size()-1) * 2;
//		else if (i==1)
//			i1 = circle.m_circlePoints.size() * 2 -1;
//		else
//			i1 = i * circle.m_circlePoints.size() + (circle.m_circlePoints.size()-1);
//
//		m_triangleVerticesRod[i1].normal = m_triangleVerticesRod[i0].normal;
//
//		//Eigen::Vector2f a0 a1; 
//		//if (i==1)	
//		//	a0 = m_triangleVerticesRod[1].texCoord;
//		//else
//		//	a0= m_triangleVerticesRod[i * circle.m_circlePoints.size()].texCoord;
//
//		//if (i==0)
//		//	a1 = m_triangleVerticesRod[(circle.m_circlePoints.size()-1) * 2].texCoord;
//		//else if (i==1)
//		//	a1 = m_triangleVerticesRod[circle.m_circlePoints.size() * 2 -1].texCoord;
//		//else
//		//	a1 = m_triangleVerticesRod[i * circle.m_circlePoints.size() + (circle.m_circlePoints.size()-1)].texCoord;
//		//std::cout << a[0] << " " << a[1] << std::endl;
//	}
//
//
//	//for (int i=0;i<m_triangleNormalsRod.size();i++)
//	//	m_triangleNormalsRod[i] = m_triangleNormalsRod[i].normalized();
//	for (int i=0;i<m_triangleVerticesRod.size();i++)
//		m_triangleVerticesRod[i].normal = m_triangleVerticesRod[i].normal.normalized();
//	
//	
//	//for (int i=0;i<m_triangleVerticesRod.size();i++)
//	//	std::cout << m_triangleVerticesRod[i].texCoord[0] << " | " << m_triangleVerticesRod[i].texCoord[1] << std::endl;
//
//	//for (int i=0;i<m_triangleIndicesRod.size();i+=6)
//	//{
//	//	Vertex v;
//	//	v.position = m_trianglePositionsRod[m_triangleIndicesRod[i]];
//	//	v.normal = m_triangleNormalsRod[m_triangleIndicesRod[i]];
//	//	v.texCoord = Eigen::Vector2f(0.0, 1.0);
//	//	m_triangleVerticesRod.push_back(v);
//
//	//	v.position = m_trianglePositionsRod[m_triangleIndicesRod[i+1]];
//	//	v.normal = m_triangleNormalsRod[m_triangleIndicesRod[i+1]];
//	//	v.texCoord = Eigen::Vector2f(0.0, 0.0);
//	//	m_triangleVerticesRod.push_back(v);
//
//	//	v.position = m_trianglePositionsRod[m_triangleIndicesRod[i+2]];
//	//	v.normal = m_triangleNormalsRod[m_triangleIndicesRod[i+2]];
//	//	v.texCoord = Eigen::Vector2f(1.0, 0.0);
//	//	m_triangleVerticesRod.push_back(v);
//
//	//	v.position = m_trianglePositionsRod[m_triangleIndicesRod[i+3]];
//	//	v.normal = m_triangleNormalsRod[m_triangleIndicesRod[i+3]];
//	//	v.texCoord = Eigen::Vector2f(1.0, 1.0);
//	//	m_triangleVerticesRod.push_back(v);
//
//	//	v.position = m_trianglePositionsRod[m_triangleIndicesRod[i+4]];
//	//	v.normal = m_triangleNormalsRod[m_triangleIndicesRod[i+4]];
//	//	v.texCoord = Eigen::Vector2f(0.0, 1.0);
//	//	m_triangleVerticesRod.push_back(v);
//
//	//	v.position = m_trianglePositionsRod[m_triangleIndicesRod[i+5]];
//	//	v.normal = m_triangleNormalsRod[m_triangleIndicesRod[i+5]];
//	//	v.texCoord = Eigen::Vector2f(1.0, 0.0);
//	//	m_triangleVerticesRod.push_back(v);
//	//}
//
//
//	//for (Eigen::Vector3f v : m_triangleNormalsRod)
//	//	std::cout << v << std::endl;		
//	//std::cout << m_trianglePositionsRod.size() << std::endl;
//	//std::cout << "Indices nr: " << m_triangleIndicesRod.size() << std::endl;
//	//std::cout << "Vertices nr: " << m_triangleVerticesRod.size() << std::endl;
//}

//inline unsigned int CatmullRom::AddUniqueElement(std::vector<Eigen::Vector3f>& vertices,
//		std::vector<Eigen::Vector3f>& normals, Eigen::Vector3f& e)
//{
//	auto comp = [&e](Eigen::Vector3f v)
//	{
//			return e.isApprox(v);
//	};
//
//	auto iterator = find_if(vertices.begin(), vertices.end(), comp);
//	if (iterator == vertices.end())
//	{
//		vertices.push_back(e);
//		normals.push_back(Eigen::Vector3f(0.0, 0.0, 0.0));
//		return vertices.size() - 1;
//	}
//	else
//		return std::distance(vertices.begin(), iterator);
//}
//
//inline unsigned int CatmullRom::AddUniqueElement(std::vector<Vertex>& vertices,
//		Vertex& e)
//{
//	auto comp = [&e](Vertex& v)
//	{
//			//return e.position.isApprox(v.position);
//			return e.position.isApprox(v.position) && e.texCoord.isApprox(v.texCoord);
//	};
//
//	auto iterator = find_if(vertices.begin(), vertices.end(), comp);
//	if (iterator == vertices.end())
//	{
//		e.normal = Eigen::Vector3f(0.0, 0.0, 0.0);
//		vertices.push_back(e);
//		return vertices.size() - 1;
//	}
//	else
//		return std::distance(vertices.begin(), iterator);
//}
//
//void CatmullRom::BufferRod()
//{
//	unsigned int vertexBufferSize = m_triangleVerticesRod.size() * sizeof(Vertex);
//	if (vertexBufferSize <= m_vertexBufferSize)
//	{
//		// Can use same buffer
//		glBindBuffer(GL_ARRAY_BUFFER, m_VBO_Rod[0]);
//		glBufferSubData(GL_ARRAY_BUFFER, 0, vertexBufferSize, m_triangleVerticesRod[0].position.data());
//		//glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, m_VBO_Rod[1]);
//		//glBufferSubData(GL_ELEMENT_ARRAY_BUFFER, 0, m_triangleIndicesRod.size() * sizeof(unsigned int), m_triangleIndicesRod.data());
//	}
//	else if (m_vertexBufferSize == 0)
//	{
//		CreateBufferRod();
//	}
//	else
//	{
//		glDeleteVertexArrays(1, &m_VAO_Rod);
//		glDeleteBuffers(2, m_VBO_Rod);
//		CreateBufferRod();
//	}
//
//}
//
//void CatmullRom::CreateBufferRod()
//{
//	glGenVertexArrays(1, &m_VAO_Rod);
//	glGenBuffers(2, m_VBO_Rod);
//	glBindVertexArray(m_VAO_Rod);
//
//	unsigned int vertexBufferSize = m_triangleVerticesRod.size() * sizeof(Vertex);
//
//	glBindBuffer(GL_ARRAY_BUFFER, m_VBO_Rod[0]);
//	glBufferData(GL_ARRAY_BUFFER, vertexBufferSize, m_triangleVerticesRod[0].position.data(), GL_DYNAMIC_DRAW);
//	// vertex position
//	glEnableVertexAttribArray(0);
//	glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex), (GLvoid*)0);
//	// vertex normal
//	glEnableVertexAttribArray(1);
//	glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex), (GLvoid*)offsetof(Vertex, normal));
//	// vertex texture coords
//	glEnableVertexAttribArray(2);
//	glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, sizeof(Vertex), (GLvoid*)offsetof(Vertex, texCoord));
//
//	glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, m_VBO_Rod[1]);
//	glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(unsigned int) * m_triangleIndicesRod.size(), m_triangleIndicesRod.data(), GL_DYNAMIC_DRAW);
//
//	glBindVertexArray(0);
//	glBindBuffer(GL_ARRAY_BUFFER, 0);
//
//	m_vertexBufferSize = vertexBufferSize;
//}
//
//void CatmullRom::DrawRod(Camera& camera)
//{
//	Eigen::Matrix4f mvp = camera.MVP * m_model.matrix();
//	glUniformMatrix4fv(m_mvpID, 1, GL_FALSE, mvp.data());
//	Eigen::Matrix4f modelview = camera.view * m_model.matrix();
//	glUniformMatrix4fv(m_mvID, 1, GL_FALSE, modelview.data());
//	Eigen::Matrix4f normalMatrix = (modelview.inverse()).transpose();
//	glUniformMatrix4fv(m_normalID, 1, GL_FALSE, normalMatrix.data());
//
//	glUniform4fv(m_colorID, 1, m_color.data());
//
//	Eigen::Vector4f lightPos(10.0, 10.0, 10.0, 1.0);
//	Eigen::Vector4f l = camera.view * lightPos;
//	//Eigen::Vector3f lightEye(l[0],l[1],l[2]);
//	Eigen::Vector3f lightEye = Eigen::Vector3f(l[0],l[1],l[2]) / l[3];
//	glUniform3fv(m_lightID, 1, lightEye.data());
//
//	glBindVertexArray(m_VAO_Rod);
//	//glDrawArrays(GL_TRIANGLES, 0, m_triangleVerticesRod.size());
//	glDrawElements(GL_TRIANGLES, m_triangleIndicesRod.size(), GL_UNSIGNED_INT, 0);
//	glBindVertexArray(0);
//}
