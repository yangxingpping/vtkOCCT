#include <TopoDS_Shape.hxx>
#include <BRepPrimAPI_MakeBox.hxx>
#include <BRepMesh_IncrementalMesh.hxx>
#include <IVtkTools_ShapeDataSource.hxx>

#include <vtkActor.h>
#include <vtkPolyDataMapper.h>
#include <vtkRenderWindow.h>
#include <vtkRenderWindowInteractor.h>
#include <vtkRenderer.h>
#include <vtkProperty.h>
#include <vtkPolyDataNormals.h>
#include <vtkCleanPolyData.h>
#include <vtkDataSetMapper.h>
#include <opencascade/IVtk_IShapeMesher.hxx>
#include <opencascade/IVtkOCC_ShapeMesher.hxx>
#include <opencascade/IVtkTools_DisplayModeFilter.hxx>
#include <opencascade/IVtkTools_ShapeObject.hxx>

int main(int argc, char* argv[])
{
	TopoDS_Shape box = BRepPrimAPI_MakeBox(100, 80, 60).Shape();
	double linearDeflection = 0.01;
	bool isRelative = false;
	double angularDeflection = 0.5;
	BRepMesh_IncrementalMesh mesher(box, linearDeflection, isRelative, angularDeflection);

	IVtkOCC_Shape::Handle vtkOccShape = new IVtkOCC_Shape(box);

	vtkSmartPointer<IVtkTools_ShapeDataSource> occSource =
		vtkSmartPointer<IVtkTools_ShapeDataSource>::New();
	occSource->SetShape(vtkOccShape);




	vtkSmartPointer<IVtkTools_DisplayModeFilter> displayFilter =
		vtkSmartPointer<IVtkTools_DisplayModeFilter>::New();
	displayFilter->SetInputConnection(occSource->GetOutputPort());
	displayFilter->SetDisplayMode(DM_Shading);

	vtkSmartPointer<vtkPolyDataMapper> mapper =
		vtkSmartPointer<vtkPolyDataMapper>::New();
	mapper->SetInputConnection(displayFilter->GetOutputPort());

	vtkSmartPointer<vtkActor> actor = vtkSmartPointer<vtkActor>::New();
	/*actor->GetProperty()->EdgeVisibilityOff();
	actor->GetProperty()->SetRepresentationToSurface();*/
	actor->SetMapper(mapper);

	vtkSmartPointer<vtkRenderer> renderer = vtkSmartPointer<vtkRenderer>::New();
	renderer->AddActor(actor);
	renderer->SetBackground(0.1, 0.2, 0.4);

	vtkSmartPointer<vtkRenderWindow> renderWindow = vtkSmartPointer<vtkRenderWindow>::New();
	renderWindow->AddRenderer(renderer);

	vtkSmartPointer<vtkRenderWindowInteractor> interactor = vtkSmartPointer<vtkRenderWindowInteractor>::New();
	interactor->SetRenderWindow(renderWindow);

	renderWindow->Render();
	interactor->Start();

	return 0;
}
