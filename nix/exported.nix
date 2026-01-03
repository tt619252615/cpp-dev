{ stdenv, cmake, ninja, httplib, openssl }:

stdenv.mkDerivation {
  pname = "click-server";
  version = "1.0.0";
  src = ./..;

  nativeBuildInputs = [
    cmake
    ninja
  ];

  buildInputs = [
    httplib
    openssl
  ];

  cmakeFlags = [
    "-DCMAKE_BUILD_TYPE=Release"
  ];

  meta = {
    description = "Simple HTTP click counting service";
    mainProgram = "click-server";
  };
}
