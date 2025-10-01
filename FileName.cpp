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

int main(int argc, char* argv[])
{
	// 1. 用 OpenCascade 创建一个 Box
	TopoDS_Shape box = BRepPrimAPI_MakeBox(100, 80, 60).Shape();

	double linearDeflection = 0.01;   // 精度，越小越精细
	bool isRelative = false;          // 使用绝对模式
	double angularDeflection = 0.5;   // 角度精度
	BRepMesh_IncrementalMesh mesher(box, linearDeflection, isRelative, angularDeflection);

	IVtkOCC_Shape::Handle vtkOccShape = new IVtkOCC_Shape(box);

	// 2. 转换成 VTK PolyData
	vtkSmartPointer<IVtkTools_ShapeDataSource> occSource =
		vtkSmartPointer<IVtkTools_ShapeDataSource>::New();
	occSource->SetShape(vtkOccShape);

	vtkNew<vtkCleanPolyData> clean;
	clean->SetInputConnection(occSource->GetOutputPort());
	clean->Update();

	/*vtkNew<vtkPolyDataNormals> normals;
	normals->SetInputConnection(occSource->GetOutputPort());
	normals->SplittingOff();
	normals->ConsistencyOn();
	normals->ComputePointNormalsOn();
	normals->Update();*/

	// 3. 创建 Mapper + Actor
	vtkSmartPointer<vtkPolyDataMapper> mapper =
		vtkSmartPointer<vtkPolyDataMapper>::New();
	mapper->SetInputConnection(occSource->GetOutputPort());



	vtkSmartPointer<vtkActor> actor =
		vtkSmartPointer<vtkActor>::New();
	actor->GetProperty()->EdgeVisibilityOff();
	actor->GetProperty()->SetInterpolationToPhong();

	actor->SetMapper(mapper);


	// 4. 创建 VTK 渲染器
	vtkSmartPointer<vtkRenderer> renderer =
		vtkSmartPointer<vtkRenderer>::New();
	renderer->AddActor(actor);
	renderer->SetBackground(0.1, 0.2, 0.4);

	vtkSmartPointer<vtkRenderWindow> renderWindow =
		vtkSmartPointer<vtkRenderWindow>::New();
	renderWindow->AddRenderer(renderer);

	vtkSmartPointer<vtkRenderWindowInteractor> interactor =
		vtkSmartPointer<vtkRenderWindowInteractor>::New();
	interactor->SetRenderWindow(renderWindow);

	renderWindow->Render();
	interactor->Start();

	return 0;
}
