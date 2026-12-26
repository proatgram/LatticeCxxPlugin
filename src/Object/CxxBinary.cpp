module;

#include <yaml-cpp/yaml.h>

module LatticeCxxPlugin.CxxBinary;

import Lattice.Registry;

using namespace LatticeCxxPlugin;

CxxBinary::CxxBinary(Constructable constructable, const std::string &identifier) :
    Lattice::Object::IBinary(constructable, identifier) {}

auto CxxBinary::Configure() -> void {
    AddStep(Step::Create(shared_from_this()->GetCapability<Schedulable>().value(), []() -> bool {
        std::this_thread::sleep_for(std::chrono::milliseconds(1000));
        return true;
    }, "id", StepDescription("Testing", "building")));
}

CxxBinaryFactory::CxxBinaryFactory(Constructable) {}

auto CxxBinaryFactory::Create(const std::string &identifier, const std::optional<std::string> &objectData) -> std::shared_ptr<Lattice::Object::IBinary> {
    std::shared_ptr<CxxBinary> cxxBinary = std::make_shared<CxxBinary>(CxxBinary::Constructable(), identifier);

    YAML::Node yaml = YAML::Load(objectData.value_or(""));

    if (yaml["properties"] && yaml["properties"]["public"]) {
        for (YAML::const_iterator it = yaml["properties"]["public"].begin(); it != yaml["properties"]["public"].end(); it++) {
            std::string propertyID = it->first.as<std::string>("LATTICE_PROPERTY_INVALID");
            if (auto factory = Lattice::Registry::GetInstance()->Query<std::shared_ptr<Lattice::IFactory<Lattice::Object::Properties::IProperty>>>(propertyID).value_or(nullptr); factory) {
                cxxBinary->AddPublicProperty(propertyID, factory->Create(propertyID, YAML::Dump(it->second)));
            }
        }
    }
    if (yaml["properties"] && yaml["properties"]["private"]) {
        for (YAML::const_iterator it = yaml["properties"]["public"].begin(); it != yaml["properties"]["public"].end(); it++) {
            std::string propertyID = it->first.as<std::string>("LATTICE_PROPERTY_INVALID");
            if (auto factory = Lattice::Registry::GetInstance()->Query<std::shared_ptr<Lattice::IFactory<Lattice::Object::Properties::IProperty>>>(propertyID).value_or(nullptr); factory) {
                cxxBinary->AddPrivateProperty(propertyID, factory->Create(propertyID, YAML::Dump(it->second)));
            }
        }
    }
    
    cxxBinary->Configure();

    return cxxBinary;
}
