# PSQ Reburn v0.52 · Daedra Seducers Redux 1.4.1

## 安装与升级

- 这是为 CodeGrizzly 制作的 Daedra Seducers Redux 1.4.1 编写的可选兼容组件。原模组及其前置仍须单独安装。只使用该安装包外层的 1.4.1，勿混用其旧版副本。需要正常工作的 RaceMenu、SKSE、PapyrusUtil 和 DSR 要求的依赖。
- 建议先落地，在人类形态下等待变身完成，关闭捏脸和互动场景，另存至新槽位。保留旧存档、同名 SKSE 文件及已有捏脸预设。不要在切脸、外部变身或飞行中拆装。
- 已整合 Aura51。停用旧版 PSQ 独立 Aura、变身和面板补丁，以免旧 DLL 抢先。PSQ 要在 MO2 左栏赢过 DSR 的四个同名控制脚本。种族插件仍由原模组提供。兼容组件没有新增 ESP。不要把 1.4.1 兼容文件用于别的版本。
- 没有使用该种族时选「不安装」。DSR Default Body 和自行生成身体的用户选「PSQ 接管双形态」。只有完全使用 DSR 自带 3BA 网格时才选第三项。它在 PSQ 内覆盖种族专属的 10 个 NIF，引用种族目录内匹配的 TRI。它不覆盖全局身体，不提供新体型。第一人称手部使用与其几何完全一致的 Hands 数据。
- 如果用了 BodySlide 自建身体、Female Hands Redone、BHUNP、独立 UBE 或改版模型，不要选第三项。原配文件不匹配、缺失或组合不一致时，独立身形保持当前形状。角色种族名不会用来强开 UBE。不同身体的服装仍须安装与之匹配的网格和滑块。
- 手动安装先按完整版说明选择框架和语言，再从 组件/20_Options/97-DaedraSeducersRedux 叠加 Bridge 的内容。仅原配 3BA 再叠加 Stock3BA。不要混装两套框架。

## 双形态与部件

1. 适用对象为已经成为 PSQ 魅魔的女性 DSR 普通或吸血鬼玩家。其他角色沿用原有处理。在人形下打开「魅魔面板 → 变身设置 → 部位设置」。身形来源在「变身身形 → 身形预设」，脸型与发型在「头部 → 发型」，角的来源在「头部 → 恶魔角」。爪在「手套」，翅膀和尾巴在各自的部位页。脸型与发型选双形态，身形选 PSQ 或保留。严格种族保护仍优先。角、尾、翼可选 PSQ、DSR 或关闭，爪可选 DSR 或关闭。已开启的 PSQ 翼优先。切换翼来源不清空已选的 AWU 样式。
2. 用 RaceMenu 的 DSR 形态滑块切到人形，编辑脸、雕刻和发型，再切到魅魔形态单独编辑，正常确认退出。预览只换脸，不扣费、不换外装、不改变世界形态。第一次没有目标脸型时用当前脸初始化。只有在捏脸保存时更新已存在的脸型，切换世界形态不会把当前穿搭写进脸型。
3. 脸型记录在 SKSE/Plugins/CharGen/Presets/PSQ-DSR52 下。请连同存档、同名 SKSE 文件一起备份。兼容组件会尝试读取与该角色编号匹配的旧 DSR 预设，不修改旧文件。缺失或损坏的脸部依赖会使该次外观切换跳过。只保存头部相关内容，体重、体型和其他模组的覆层取自切换时的当前状态。
4. 在地面上使用 PSQ 或 DSR 的变身键或法术，均由 PSQ 管理转换、扣费和恢复。两者绑定同一按键时，只由 PSQ 处理该按键。旧的种族翼和爪子开关不再独立执行穿脱。DSR 自己的飞行键只在 DSR 翼生效且没有 WingFlight 后端时负责起飞。飞行时先落地再解除。
5. DSR 实体部件随 PSQ 装备记录处理，外来物品占用冲突槽时跳过种族装饰。魔法翼只回收本次授予的法术。纹身仍由 PSQ 统一管理，临时高亮结束后恢复正常遮挡，未确认归属的覆层不做批量清除。若调整了已穿戴的种族式样，解除后再完整变身一次。
6. 遇到问题查看 PSQ Appearance.log 中的 [PSQ-DSR]，重点看 controllers、stock3BA、face、preserve slot。stock3BA=false 在普通接管路线属于预期。退回时在正常人形下恢复上一套完整安装和相配套的存档，手动安装须撤下 Bridge 和 Stock3BA 提供的文件。不要删除原种族模组的脚本或捏脸数据。

## In-game checks

Use a separate human-form save. Confirm PSQ wins the four DSR controller scripts. In RaceMenu, change hair and a facial slider in each DSR form, then confirm and reopen. Check that the actual world form is unchanged. Test normal and vampire forms, two full transformations and reversions, a save reload and a return from an external form. Verify the energy cost once per manual entry and that the human face and original clothing return. Try occupied slots 40 and 61, an external wing, a DSR wing and both tattoo systems. Land before reverting. Verify your own tattoos survive and no temporary PSQ tattoo persists in exported presets.

## Credits and scope

Daedra Seducers Redux by CodeGrizzly. This local compatibility build uses adapted controller scripts from the supplied 1.4.1 source. The separately selected mesh option changes only the BODYTRI string and string-length metadata of the supplied stock meshes. It does not include the original race plugin or a separate copy of the original TRI files. Verify distribution permissions before sharing adapted files. Offline validation does not certify in-game visuals or save loading.
