protoc -I="C:\Users\taejeong\source\repos\ServerFramework_v2\Server\Protocol" --cpp_out="C:\Users\taejeong\source\repos\ServerFramework_v2\Server" protocol.proto enum.proto struct.proto
protoc -I="C:\Users\taejeong\source\repos\ServerFramework_v2\Server\Protocol" --csharp_out="C:\Users\taejeong\Desktop\Systems\3D MMO Test\Assets\Scripts\Protocol" protocol.proto enum.proto struct.proto

::xcopy /y "C:\Users\taejeong\Desktop\Systems\SimulationServer\Assets\Scripts\Protocol.cs" "C:\Users\taejeong\Desktop\Systems\Unknown 2D\Assets\Scripts"

pause