# PSQ Reburn v0.53 手动安装

普通玩家建议使用同版本 FOMOD。这个包是手动安装的文件库，请勿把压缩包整体当成模组启用。

先在空的临时目录合并「通用」和「外观」中选定的一个子目录。两次都复制目录里的内容。合并后应能看到 scripts、SKSE、框架、语言、组件等文件夹。不要同时复制两个外观目录。

- BodyChangeNG 需要独立安装 Body Change NG 1.3.8。让 PSQ 的联动接口覆盖原文件。
- OBody-OSkin 需要另装 OBody NG 5.3.2 与 OSkin NG 1.3.0，停用 Body Change NG。

在 MO2 新建空模组，按以下顺序从临时目录复制文件。

1. 使用 SexLab 1.63 时复制根目录游戏文件，跳过「框架」「语言」「组件」。使用 SexLab P+ 时在此基础上覆盖「框架/SexLab-PPlus」的内容。使用 OStim Standalone 时只复制「框架/OStim」里的内容。
2. 默认简体中文。如需其他语言，按框架选「语言/SexLab-1.63」「语言/SexLab-PPlus」或「语言/OStim」，再从 EN、JP、TW、KR 中选一个目录，将里面的文件覆盖到模组根目录。
3. 按需添加组件。使用 Daedra Seducers Redux 1.4.1 时，复制「组件/20_Options/97-DaedraSeducersRedux/Bridge」的内容。只有原配 3BA 才叠加同级的 Stock3BA。其他组件的按条件组合请使用 FOMOD。
4. 启用本体及所选框架的插件，检查所需前置和文件优先级。旧版、旧面板、独立纹身和旧修复补丁请保持停用。旧档更换外观方案前先结束场景、解除变身、安全落地并备份存档，之后再从魅魔面板选择身形和皮肤。切换互动框架请使用独立存档。

全身进化纹身适用于 3BA。启用时会替代所有其他 PSQ 纹身，关闭后可恢复原来的选择。无需另装手选纹身扩展。

## Manual installation

Merge the contents of 通用 with exactly one subfolder under 外观 into a temporary folder. For OStim copy only the contents of 框架/OStim into a fresh mod. For SexLab take the root files excluding 框架, 语言 and 组件 and overlay 框架/SexLab-PPlus only for P+. For non-Chinese installations, copy the contents of the appropriate folder under 语言 for your framework and language last. Optional components are under 组件. The FOMOD handles automatic selection.
