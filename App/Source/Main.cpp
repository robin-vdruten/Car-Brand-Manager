#include "Core/Application.h"

#include "PracticumLayer.h"
#include "LoadingLayer.h"

int main()
{
	Core::ApplicationSpecification appSpec;
	appSpec.Name = "Database-Eindopracht";
	appSpec.WindowSpec.Width = 1920;
	appSpec.WindowSpec.Height = 1080;
	appSpec.WindowSpec.CustomTitlebar = true;

	Core::Application application(appSpec);
	application.PushLayer<PracticumLayer>();
	application.PushLayer<LoadingLayer>();
	application.Run();
}
