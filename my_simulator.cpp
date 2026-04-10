#include "chrono/fea/ChElementSpring.h"
#include "chrono/fea/ChElementBar.h"
#include "chrono/fea/ChElementHexaCorot_8.h"
#include "chrono/fea/ChElementTetraCorot_4.h"
#include "chrono/fea/ChMesh.h"
#include "chrono/fea/ChMeshFileLoader.h"
#include "chrono/fea/ChLinkPointFrame.h"
#include "chrono/fea/ChVisualizationFEAmesh.h"
#include "chrono_irrlicht/ChIrrApp.h"
#include <chrono/physics/ChBodyEasy.h>
#include "chrono/physics/ChSystemSMC.h"
#include "chrono/solver/ChIterativeSolverLS.h"

using namespace chrono;
using namespace chrono::fea;
using namespace chrono::irrlicht;

using namespace irr;

void WallAndBeamScene(ChIrrApp& application, ChSystemSMC& my_system)
{
}

void CubesBeamScene(ChIrrApp& application, ChSystemSMC& my_system)
{
	//TODO #6
	//create a MESH (ChMesh)
	//https://api.projectchrono.org/classchrono_1_1fea_1_1_ch_mesh.html

	auto my_mesh = chrono_types::make_shared<ChMesh>();

	//TODO #7
	//configure the MATERIAL (ChContinuumElastic) 
	//https://api.projectchrono.org/classchrono_1_1fea_1_1_ch_continuum_elastic.html

	auto my_material = chrono_types::make_shared<ChContinuumElastic>();
	my_material->Set_E(0.010e9); //tipul de elasticitate, valoarea e pt cauciuc
	my_material->Set_v(0.3); //cat sa se deformeze
	my_material->Set_RayleighDampingK(0.001); //amortizare
	my_material->Set_density(1000); //influenteaza masa si volumul

	//TODO #8
	//create a CUBE
	//HINT : There must be 8 nodes(ChNodeFEAxyz) that forms an element(ChElementHexaCorot_8)
	//https://api.projectchrono.org/classchrono_1_1fea_1_1_ch_node_f_e_axyz.html
	//https://api.projectchrono.org/classchrono_1_1fea_1_1_ch_element_hexa_corot__8.html
	//find a formula to create a set of cubes (see image in the presentation)
	//set the material created for each element
	//add the mesh into your system
	
	double sy=0.1;
	double sz=0.1;
	std::shared_ptr<ChNodeFEAxyz> h1nodelower;
	std::shared_ptr<ChNodeFEAxyz> h2nodelower;
	std::shared_ptr<ChNodeFEAxyz> h3nodelower;
	std::shared_ptr<ChNodeFEAxyz> h4nodelower;

	for (int i = 0;i < 6;i++)
	{
		double sx = 0.1 * i;
		auto h1node=chrono_types::make_shared<ChNodeFEAxyz>(ChVector<>(sx,sy,0));
		auto h2node=chrono_types::make_shared<ChNodeFEAxyz>(ChVector<>(sx,sy,sz));
		auto h3node=chrono_types::make_shared<ChNodeFEAxyz>(ChVector<>(sx,0,sz));
		auto h4node=chrono_types::make_shared<ChNodeFEAxyz>(ChVector<>(sx,0,0));
		
		my_mesh->AddNode(h1node);
		my_mesh->AddNode(h2node);
		my_mesh->AddNode(h3node);
		my_mesh->AddNode(h4node);	

		if (i > 0)
		{
			auto helement=chrono_types::make_shared<ChElementHexaCorot_8>();
			helement->SetNodes(h1nodelower, h2nodelower, h3nodelower, h4nodelower, h1node, h2node, h3node, h4node);
			helement->SetMaterial(my_material);
			my_mesh->AddElement(helement);
		}

		h1nodelower = h1node;
		h2nodelower = h2node;
		h3nodelower = h3node;
		h4nodelower = h4node;
	}
	

	//TODO #9
	//set an initial displacement to a node

	h1nodelower->SetPos(h4nodelower->GetX0() + ChVector<>(0.1,0.1,0));

	//TODO #10
	//apply a force to a node

	h1nodelower->SetForce(ChVector<>(0, -1000, 0));

	//TODO #11
	//add the mesh to the system

	my_system.AddMesh(my_mesh);

	//TODO #17
	//create an invisible BODY (ChBody) 
	//https://api.projectchrono.org/classchrono_1_1_ch_body.html

	auto chbody = std::make_shared<chrono::ChBody>();
	chbody->SetBodyFixed(true);
	my_system.Add(chbody);

	//TODO #18
	//for each node that you want to be fixed, create a CONSTRAINT (ChLinkPointFrame) 
	//and use the Initialize method to tie it to the just created body
	//https://api.projectchrono.org/classchrono_1_1fea_1_1_ch_link_point_frame.html
	//add the constraint into your system
	//if you want to visualize the constraints you can add the following code for each constraint
	//it will attach a small grey cube on those nodes that have a constraint
	//auto mboxfloor = chrono_types::make_shared<ChBoxShape>();
	//mboxfloor->GetBoxGeometry().Size = ChVector<>(0.005);
	//constraint->AddAsset(mboxfloor);
	//build solution

	for (int i = 0;i < my_mesh->GetNnodes();i++)
	{
		if (auto nNode = std::dynamic_pointer_cast<ChNodeFEAxyz>(my_mesh->GetNode(i)))
		{
			if (nNode->GetPos().y() == 0.)
			{
				auto constraint = chrono_types::make_shared<ChLinkPointFrame>();
				constraint->Initialize(nNode, chbody);
				my_system.Add(constraint);

				auto mboxfloor = chrono_types::make_shared<ChBoxShape>();
				mboxfloor->GetBoxGeometry().Size = ChVector<>(0.005);
				constraint->AddAsset(mboxfloor);
			}
		}
	}

	auto mvisualizemesh = chrono_types::make_shared<ChVisualizationFEAmesh>(*(my_mesh.get()));
	mvisualizemesh->SetFEMdataType(ChVisualizationFEAmesh::E_PLOT_NODE_SPEED_NORM);
	mvisualizemesh->SetColorscaleMinMax(0.0, 5.50);
	mvisualizemesh->SetShrinkElements(true, 0.85);
	mvisualizemesh->SetSmoothFaces(true);
	my_mesh->AddAsset(mvisualizemesh);

	auto mvisualizemeshref = chrono_types::make_shared<ChVisualizationFEAmesh>(*(my_mesh.get()));
	mvisualizemeshref->SetFEMdataType(ChVisualizationFEAmesh::E_PLOT_SURFACE);
	mvisualizemeshref->SetWireframe(true);
	mvisualizemeshref->SetDrawInUndeformedReference(true);
	my_mesh->AddAsset(mvisualizemeshref);

	auto mvisualizemeshC = chrono_types::make_shared<ChVisualizationFEAmesh>(*(my_mesh.get()));
	mvisualizemeshC->SetFEMglyphType(ChVisualizationFEAmesh::E_GLYPH_NODE_DOT_POS);
	mvisualizemeshC->SetFEMdataType(ChVisualizationFEAmesh::E_PLOT_NONE);
	mvisualizemeshC->SetSymbolsThickness(0.006);
	my_mesh->AddAsset(mvisualizemeshC);

	//TODO #12
	//add the ASSETS for the application (AssetBindAll and AssetUpdateAll)

	application.AssetBindAll();
	application.AssetUpdateAll();

	// Simulation loop
	//TODO #13
	//set the TIME STEPPER for the system (we will use EULER_IMPLICIT_LINEARIZED)

	my_system.SetTimestepperType(chrono::ChTimestepper::Type::EULER_IMPLICIT_LINEARIZED);


	//TODO #14 
	//create a SOLVER (ChSolverMINRES) for the system
	//https://api.projectchrono.org/classchrono_1_1_ch_solver_m_i_n_r_e_s.html

	auto solver = chrono_types::make_shared<ChSolverMINRES>();
	solver->SetMaxIterations(100);
	solver->SetTolerance(1e-10);
	solver->EnableDiagonalPreconditioner(true);
	solver->EnableWarmStart(true);
	solver->SetVerbose(false);

	my_system.SetSolver(solver);

	//TODO #15
	//add the TIME STEP for the application

	application.SetTimestep(0.001);

	//TODO #16 
	//Build the solution
}

int main(int argc, char* argv[]) 
{
	//TODO #1 
	//set the path to the Chrono data directory

	SetChronoDataPath(CHRONO_DATA_DIR);

	//TODO #2
	//create a ChSystemSMC
	//https://api.projectchrono.org/classchrono_1_1_ch_system_s_m_c.html

	ChSystemSMC my_system;

	//TODO #3
	//create a ChIrrApp	
	//https://api.projectchrono.org/classchrono_1_1irrlicht_1_1_ch_irr_app.html

	ChIrrApp my_application(&my_system, L"MY APP", irr::core::dimension2d<u32>(800, 600), VerticalDir::Y, false, false, true);

	//TODO #4
	//add: logo, sky, lights and camera

	my_application.AddTypicalLogo();
	my_application.AddTypicalSky();
	my_application.AddTypicalLights();
	my_application.AddTypicalCamera(core::vector3df(2, 0, -1));

	//TODO #5 -> go to CubesBeamScene function
	CubesBeamScene(my_application, my_system);

	//TODO #19 -> go to WallAndBeamScene function
	//WallAndBeamScene(application, my_system);

	while (my_application.GetDevice()->run()) 
	{
		my_application.BeginScene();
		my_application.DrawAll();
		my_application.DoStep();
		my_application.EndScene();
	}

	return 0;
}