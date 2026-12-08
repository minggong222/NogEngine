/**
 * @file FMaterialGraphDocument.h
 * @brief 머티리얼 그래프 편집 상태와 편집 명령을 관리하고 검증 결과를 기록합니다.
 * @ingroup Editor
 */

#pragma once

#include "Asset/MaterialGraph/FMaterialGraph.h"
#include "TGL/Graph.h"

namespace Editor {
    class FMaterialGraphDocument final : public TGL::FGraphSnapshot, public TGL::FGraphSchema {
    public:
        explicit FMaterialGraphDocument(const Asset::FMaterialGraph& Graph);

    public:
        const Asset::FMaterialGraph& GetGraph() const;
        void SetDiagnostic(Uint32 Expression, const Core::FString& Error);
        std::vector<TGL::FDiagnostic> ValidateDocument(const TGL::FGraphView& View) const override;

    private:
        std::vector<TGL::FNodeAction> CollectNodeActions(const TGL::FGraphView& View, const std::optional<TGL::FEndpoint>& From, const TGL::FPinView* FromPin) const override;
        bool ArePinTypesCompatible(const TGL::FPinView& Output, const TGL::FPinView& Input) const override;
        TGL::FConnectionResult CheckConnectionRules(const TGL::FGraphView& View, const TGL::FConnect& Connection) const override;
        TGL::FEditResult ApplyEdit(const TGL::FCreateNode& Edit) override;
        TGL::FEditResult ApplyEdit(const TGL::FConnect& Edit) override;
        TGL::FEditResult ApplyEdit(const TGL::FMoveNodes& Edit) override;
        TGL::FEditResult ApplyEdit(const TGL::FDeleteSelection& Edit) override;
        TGL::FEditResult ApplyEdit(const TGL::FSetProperty& Edit) override;
        TGL::FEditResult ApplyEdit(const TGL::FDisconnectInputs& Edit) override;
        void Refresh() override;

    private:
        Asset::FMaterialGraph mGraph{};
        std::optional<TGL::FDiagnostic> mDiagnostic{};
        Uint32 mNextId{1};
    };
}
