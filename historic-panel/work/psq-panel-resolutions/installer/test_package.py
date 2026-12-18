"""Check actual FOMOD choices and failure cases without publishing an archive."""
from pathlib import Path
from tempfile import TemporaryDirectory
import unittest
import xml.etree.ElementTree as ET
from zipfile import ZipFile

import panel_package as package


class PanelInstallerTests(unittest.TestCase):
    def setUp(self):
        with ZipFile(package.BASE) as base:
            self.config = ET.fromstring(base.read(package.MENU))
        self.assets = package.add_options(self.config)

    def test_exactly_one_default_and_three_sizes(self):
        group, = self.config.findall(f"./installSteps/installStep[@name='{package.STEP}']/optionalFileGroups/group")
        self.assertEqual(group.get("type"), "SelectExactlyOne")
        choices = group.findall("plugins/plugin")
        self.assertEqual([p.get("name") for p in choices], [label for _, label in package.OPTIONS])
        self.assertEqual([p.find("typeDescriptor/type").get("name") for p in choices], ["Recommended", "Optional", "Optional"])

    def test_three_installs_each_contain_only_the_selected_swf(self):
        with TemporaryDirectory(dir=Path(__file__).parent) as temporary:
            for size, _ in package.OPTIONS:
                path = Path(temporary) / size / package.SWF
                path.parent.mkdir(parents=True)
                selected = self.assets[f"payload/90-Panel/{size}/{package.SWF}"]
                path.write_bytes(selected)
                self.assertEqual(path.read_bytes(), (package.LAYOUT / "variants" / size / package.SWF).read_bytes())
                self.assertEqual(list(path.parents[1].rglob("*.swf")), [path])

    def test_options_are_not_under_a_folder_install(self):
        for folder in self.config.findall(".//folder"):
            prefix = folder.get("source").rstrip("/") + "/"
            self.assertFalse(any(member.startswith(prefix) for member in self.assets))

    def test_existing_steps_and_conditions_preserved(self):
        self.config.find("installSteps").remove(self.config.find(f"installSteps/installStep[@name='{package.STEP}']"))
        with ZipFile(package.BASE) as base:
            original = ET.fromstring(base.read(package.MENU))
        self.assertEqual(ET.tostring(self.config), ET.tostring(original))

    def test_duplicate_group_rejected(self):
        with self.assertRaisesRegex(ValueError, "Unexpected base"):
            package.add_options(self.config)

    def test_current_dll_supports_panel(self):
        self.assertGreaterEqual(package.api_number((package.MOD / package.DLL).read_bytes()), 51)


if __name__ == "__main__":
    unittest.main()
